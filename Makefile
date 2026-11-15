CXX = g++
CPPFLAGS += -Ithird_party/imgui -Ithird_party/imgui/backends -Ithird_party/glfw/include
CXXFLAGS += -std=c++17 -MMD -MP -O2
LDLIBS = lib/libraylib.a -framework CoreVideo -framework IOKit -framework Cocoa -framework GLUT -framework OpenGL

IMGUI_SOURCES = third_party/imgui/imgui.cpp third_party/imgui/imgui_draw.cpp \
                third_party/imgui/imgui_tables.cpp third_party/imgui/imgui_widgets.cpp \
                third_party/imgui/backends/imgui_impl_glfw.cpp \
                third_party/imgui/backends/imgui_impl_opengl3.cpp
SOURCES = $(wildcard *.cpp) $(IMGUI_SOURCES)
OBJECTS = $(patsubst %.cpp,build/%.o,$(SOURCES))

.PHONY: default clean
default: d

d: $(OBJECTS) lib/libraylib.a
	$(CXX) $(OBJECTS) $(LDLIBS) -o $@

build/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf build d

-include $(OBJECTS:.o=.d)
