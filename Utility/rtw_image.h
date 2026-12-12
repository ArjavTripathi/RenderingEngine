#pragma once

#include <string>

class rtw_image {
    public:
        rtw_image() {}
        rtw_image(const std::string& filename);
        ~rtw_image();

        rtw_image(const rtw_image&) = delete;
        rtw_image& operator=(const rtw_image&) = delete;

        bool load(const std::string& filename);

        int width() const { return image_width; }
        int height() const { return image_height; }

        const float* pixel_data(int x, int y) const;

    private:
        float* data = nullptr;
        int image_width = 0;
        int image_height = 0;
};
