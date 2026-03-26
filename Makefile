CXX      := g++
CXXFLAGS := -std=c++17 -Wall -O2

# macOS frameworki
LDFLAGS  := -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo
LIBS     := -lGLEW -lglfw -lassimp

# Homebrew: Apple Silicon (/opt/homebrew) i Intel (/usr/local)
INCLUDES := -I/opt/homebrew/include -I/usr/local/include
LIBDIRS  := -L/opt/homebrew/lib -L/usr/local/lib

TARGET := akwarium
BUILD  := build

SRCS := main.cpp \
        Camera.cpp \
        FishFactory.cpp \
        Floor.cpp \
        IndexBuffer.cpp \
        LightBeam.cpp \
        MultiMeshModel.cpp \
        Renderer.cpp \
        Shader.cpp \
        Texture.cpp \
        VertexArray.cpp \
        VertexBuffer.cpp \
        VertexBufferLayout.cpp \
        stb_image.cpp

OBJS := $(patsubst %.cpp,$(BUILD)/%.o,$(SRCS))

.PHONY: all clean run

all: $(BUILD)/$(TARGET) res_copy

$(BUILD)/$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ $(LDFLAGS) $(LIBDIRS) $(LIBS) -o $@

$(BUILD)/%.o: %.cpp | $(BUILD)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD):
	mkdir -p $(BUILD)

res_copy: $(BUILD)/$(TARGET)
	@cp -r res $(BUILD)/res 2>/dev/null || true

run: all
	cd $(BUILD) && ./$(TARGET)

clean:
	rm -rf $(BUILD)
