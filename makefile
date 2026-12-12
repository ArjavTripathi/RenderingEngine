CXX := c++
# Default flags (Release)
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -MMD -MP -pthread

INCDIRS := Utility Vectors WorldObjects
CXXFLAGS += $(addprefix -I,$(INCDIRS))

TARGET := raytracer
SOURCES := main.cpp $(wildcard Utility/*.cpp Vectors/*.cpp WorldObjects/*.cpp)
OBJECTS := $(SOURCES:.cpp=.o)
DEPS := $(OBJECTS:.o=.d)

.PHONY: all run clean debug release

all: $(TARGET)

# Override flags for debug and build
debug: CXXFLAGS := -std=c++17 -g -O0 -Wall -Wextra -MMD -MP -pthread $(addprefix -I,$(INCDIRS))
debug: clean $(TARGET)

release: clean all

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJECTS) $(DEPS) $(TARGET) image.png image.hdr

-include $(DEPS)
