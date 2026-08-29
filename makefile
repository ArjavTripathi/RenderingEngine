CXX := c++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -MMD -MP

INCDIRS := Utility Vectors WorldObjects
CXXFLAGS += $(addprefix -I,$(INCDIRS))

TARGET := raytracer
SOURCES := main.cpp $(wildcard Utility/*.cpp Vectors/*.cpp WorldObjects/*.cpp)
OBJECTS := $(SOURCES:.cpp=.o)
DEPS := $(OBJECTS:.o=.d)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJECTS) $(DEPS) $(TARGET) image.png

-include $(DEPS)
