CXX := c++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra

INCDIRS := Utility Vectors WorldObjects
CXXFLAGS += $(addprefix -I,$(INCDIRS))

TARGET := raytracer
SOURCES := main.cpp $(wildcard Utility/*.cpp Vectors/*.cpp WorldObjects/*.cpp)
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
