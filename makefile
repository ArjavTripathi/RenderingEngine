CXX := c++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra

TARGET := raytracer
SOURCES := main.cpp Vec3.cpp Ray.cpp Color.cpp hittable.cpp hittable_list.cpp sphere.cpp
OBJECTS := $(SOURCES:.cpp=.o)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJECTS) $(TARGET) image.png
