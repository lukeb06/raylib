ifeq ($(OS),Windows_NT)
    PLATFORM_OS = WINDOWS
    RAYLIB_PLATFORM = PLATFORM_DESKTOP
    CXX = g++
    TARGET = main.exe
    RM = del /Q /F
    SYS_LDFLAGS = -lopengl32 -lgdi32 -lwinmm
else
    UNAME_S := $(shell uname -s)
    ifeq ($(UNAME_S),Linux)
        PLATFORM_OS = LINUX
        RAYLIB_PLATFORM = PLATFORM_DESKTOP
        CXX = g++
        TARGET = main
        RM = rm -f
        SYS_LDFLAGS = -lGL -lm -lpthread -ldl -lrt -lX11
    endif
    ifeq ($(UNAME_S),Darwin)
        PLATFORM_OS = MACOS
        RAYLIB_PLATFORM = PLATFORM_DESKTOP
        CXX = clang++
        TARGET = main
        RM = rm -f
        SYS_LDFLAGS = -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo
    endif
endif

RAYLIB_DIR = $(CURDIR)/raylib
RAYLIB_SRC = $(RAYLIB_DIR)/src
RAYLIB_LIB = $(RAYLIB_SRC)/libraylib.a

CXXFLAGS = -Wall -Wextra -std=c++17 -I$(RAYLIB_SRC)

LDFLAGS  = -L$(RAYLIB_SRC) -lraylib $(SYS_LDFLAGS)

SRCS = $(wildcard src/*.cpp) $(wildcard src/*/*.cpp)

.PHONY: all clean clean_all

all: $(TARGET)

$(TARGET): $(SRCS) $(RAYLIB_LIB)
	@echo "Compiling application for $(PLATFORM_OS)..."
	$(CXX) $(SRCS) -o $(TARGET) $(CXXFLAGS) $(LDFLAGS)

$(RAYLIB_LIB):
	@echo "--------------------------------------------------------"
	@echo "raylib static library missing! Compiling from source..."
	@echo "--------------------------------------------------------"
	$(MAKE) -C $(RAYLIB_SRC) PLATFORM=$(RAYLIB_PLATFORM)
	@echo "--------------------------------------------------------"
	@echo "raylib build complete! Compiling project..."
	@echo "--------------------------------------------------------"

clean:
	$(RM) $(TARGET)

clean_all: clean
	$(MAKE) -C $(RAYLIB_SRC) clean

