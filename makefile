.PHONY: all run clean fresh

all:
	@test -f build/CMakeCache.txt || cmake -B build
	@cmake --build build -j

run: all
	./build/raytracer $(SPP)

clean:
	@cmake --build build --target clean

fresh:
	rm -rf build
