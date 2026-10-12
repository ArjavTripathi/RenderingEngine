#include "mesh.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

#include "bvh.h"
#include "triangle.h"

namespace {

struct face_vertex {
    int v = -1;
    int vt = -1;
    int vn = -1;
};

// Resolves a 1-based (or negative, relative) OBJ index to a 0-based one.
int resolve_index(int idx, size_t count) {
    if (idx > 0) return idx - 1;
    if (idx < 0) return int(count) + idx;
    return -1;
}

// Parses "v", "v/vt", "v//vn" or "v/vt/vn".
face_vertex parse_face_vertex(const std::string& token, size_t nv, size_t nvt, size_t nvn) {
    face_vertex fv;
    int idx[3] = {0, 0, 0};
    int field = 0;
    std::string cur;
    for (size_t i = 0; i <= token.size(); i++) {
        if (i == token.size() || token[i] == '/') {
            if (!cur.empty() && field < 3) idx[field] = std::stoi(cur);
            cur.clear();
            field++;
        } else {
            cur += token[i];
        }
    }
    fv.v = resolve_index(idx[0], nv);
    fv.vt = idx[1] ? resolve_index(idx[1], nvt) : -1;
    fv.vn = idx[2] ? resolve_index(idx[2], nvn) : -1;
    return fv;
}

} // namespace

std::shared_ptr<hittable> load_obj(const std::string& filename, std::shared_ptr<material> mat,
                                   double scale, const vec3& offset) {
    std::ifstream file(filename);
    if (!file) throw std::runtime_error("load_obj: cannot open '" + filename + "'");

    std::vector<point3> positions;
    std::vector<vec3> uvs; // (u, v, unused)
    std::vector<vec3> normals;
    std::vector<std::shared_ptr<hittable>> triangles;

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        std::string tag;
        ss >> tag;

        if (tag == "v") {
            double x, y, z;
            ss >> x >> y >> z;
            positions.push_back(vec3(x, y, z) * scale + offset);
        } else if (tag == "vt") {
            double u = 0, v = 0;
            ss >> u >> v;
            uvs.push_back(vec3(u, v, 0));
        } else if (tag == "vn") {
            double x, y, z;
            ss >> x >> y >> z;
            normals.push_back(vec3(x, y, z));
        } else if (tag == "f") {
            std::vector<face_vertex> verts;
            std::string token;
            while (ss >> token) verts.push_back(parse_face_vertex(token, positions.size(), uvs.size(), normals.size()));
            if (verts.size() < 3) continue;

            for (size_t i = 1; i + 1 < verts.size(); i++) {
                const face_vertex* fv[3] = {&verts[0], &verts[i], &verts[i + 1]};

                bool ok = true;
                for (auto f : fv) ok = ok && f->v >= 0 && f->v < int(positions.size());
                if (!ok) throw std::runtime_error("load_obj: bad vertex index in '" + filename + "'");

                auto tri = std::make_shared<triangle>(positions[fv[0]->v], positions[fv[1]->v], positions[fv[2]->v], mat);

                bool has_uv = true, has_n = true;
                for (auto f : fv) {
                    has_uv = has_uv && f->vt >= 0 && f->vt < int(uvs.size());
                    has_n = has_n && f->vn >= 0 && f->vn < int(normals.size());
                }
                if (has_uv) {
                    tri->set_uvs(uvs[fv[0]->vt].x(), uvs[fv[0]->vt].y(),
                                 uvs[fv[1]->vt].x(), uvs[fv[1]->vt].y(),
                                 uvs[fv[2]->vt].x(), uvs[fv[2]->vt].y());
                }
                if (has_n) {
                    tri->set_normals(normals[fv[0]->vn], normals[fv[1]->vn], normals[fv[2]->vn]);
                }
                triangles.push_back(tri);
            }
        }
    }

    if (triangles.empty()) throw std::runtime_error("load_obj: no faces found in '" + filename + "'");
    return std::make_shared<bvh_node>(triangles, 0, triangles.size());
}
