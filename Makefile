# Makefile for Presto Framework Mini

# Compiler
CC = gcc

# Detect raylib using pkg-config
RAYLIB_PKG := $(shell pkg-config --exists raylib 2>/dev/null && echo "yes" || echo "no")

ifeq ($(RAYLIB_PKG),yes)
    # Use pkg-config if available
    RAYLIB_CFLAGS := $(shell pkg-config --cflags raylib)
    RAYLIB_LDFLAGS := $(shell pkg-config --libs raylib)
else
    # Fallback: try common installation paths
    RAYLIB_PATHS := /usr/local/include /usr/include /opt/raylib/include ~/raylib/src ./raylib/src
    RAYLIB_LIB_PATHS := /usr/local/lib /usr/lib /opt/raylib/lib ~/raylib/src ./raylib/src
    
    # Find raylib header and library (prefer same directory)
    RAYLIB_FOUND_PATH := $(shell for path in $(RAYLIB_PATHS); do \
        if [ -f "$$path/raylib.h" ]; then \
            echo "$$path"; \
            break; \
        fi \
    done)
    
    # Set include path
    RAYLIB_INCLUDE := $(if $(RAYLIB_FOUND_PATH),-I$(RAYLIB_FOUND_PATH),)
    
    # Try to find library in the same directory as header first, then in standard lib paths
    RAYLIB_LIBDIR := $(shell \
        if [ -n "$(RAYLIB_FOUND_PATH)" ] && [ -f "$(RAYLIB_FOUND_PATH)/libraylib.a" -o -f "$(RAYLIB_FOUND_PATH)/libraylib.so" ]; then \
            echo "-L$(RAYLIB_FOUND_PATH)"; \
        else \
            for path in $(RAYLIB_LIB_PATHS); do \
                if [ -f "$$path/libraylib.a" ] || [ -f "$$path/libraylib.so" ]; then \
                    echo "-L$$path"; \
                    break; \
                fi \
            done; \
        fi)
    
    RAYLIB_CFLAGS := $(RAYLIB_INCLUDE)
    RAYLIB_LDFLAGS := $(RAYLIB_LIBDIR) -lraylib -lm -lpthread -ldl -lrt -lX11
endif

# Final flags
CFLAGS = -Wall -Wextra -std=c23 -O2 $(RAYLIB_CFLAGS)
LDFLAGS = $(RAYLIB_LDFLAGS)

# Directories
SRCDIR = SOURCE
OBJDIR = obj
BINDIR = bin

# Source files
MAIN_SRC = $(SRCDIR)/main.c
FRAMEWORK_SRCS = $(wildcard $(SRCDIR)/*/*.c) $(wildcard $(SRCDIR)/*/*/*.c)
ALL_SRCS = $(MAIN_SRC) $(FRAMEWORK_SRCS)

# Object files
OBJ_FILES = $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(ALL_SRCS))

# Output targets
TARGET = $(BINDIR)/presto_mini

# Windows cross-compilation
WINDOWS_OUT = $(BINDIR)/presto_mini_windows.exe

# Check if raylib is available
check-raylib:
	@echo "Checking for raylib..."
ifeq ($(RAYLIB_PKG),yes)
	@echo "✓ Found raylib via pkg-config"
	@echo "  CFLAGS: $(RAYLIB_CFLAGS)"
	@echo "  LDFLAGS: $(RAYLIB_LDFLAGS)"
else ifneq ($(RAYLIB_CFLAGS),)
	@echo "✓ Found raylib at: $(RAYLIB_CFLAGS)"
	@echo "  LDFLAGS: $(RAYLIB_LDFLAGS)"
else
	@echo "✗ raylib not found!"
	@echo ""
	@echo "Please install raylib using one of these methods:"
	@echo "1. Package manager: sudo apt install libraylib-dev (Ubuntu/Debian)"
	@echo "2. From source: make install-raylib"
	@echo "3. Place raylib in one of these directories:"
	@echo "   - /usr/local/include and /usr/local/lib"
	@echo "   - ~/raylib/src"
	@echo "   - ./raylib/src"
	@echo ""
	@echo "If you built raylib from source and see this message, you may need to set PKG_CONFIG_PATH so pkg-config can find raylib.pc:"
	@echo "  export PKG_CONFIG_PATH=\"/path/to/raylib/pc/files:$$PKG_CONFIG_PATH\""
	@echo "See the README.md for more details."
	@false
endif

# Default goal
.DEFAULT_GOAL := build

# all build
all: check-raylib build

# Create necessary directories
directories:
	@mkdir -p $(OBJDIR)
	@mkdir -p $(BINDIR)

# Build target
build: directories $(TARGET)

$(TARGET): $(OBJ_FILES)
	@echo "Linking $(TARGET)..."
	$(CC) $(OBJ_FILES) -o $@ $(LDFLAGS)
	@echo "✓ Built: $@"

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Run the build
run: build
	@echo "Running $(TARGET)..."
	@$(TARGET)

# Clean build files
clean:
	@echo "Cleaning build files..."
	@rm -rf $(OBJDIR) $(BINDIR)

# Install raylib from source
install-raylib:
	@echo "Installing raylib from source..."
	@if [ ! -d "$(HOME)/raylib" ]; then \
		echo "Cloning raylib..."; \
		git clone https://github.com/raysan5/raylib.git $(HOME)/raylib; \
	else \
		echo "raylib directory exists, updating..."; \
		cd $(HOME)/raylib && git pull; \
	fi
	@echo "Building raylib..."
	@cd $(HOME)/raylib/src && make PLATFORM=PLATFORM_DESKTOP
	@echo "✓ raylib installed to $(HOME)/raylib"
	@echo "  You can now run 'make' to build the project"
	@echo "  If you see errors about raylib not found, set PKG_CONFIG_PATH as follows:"

# Environment diagnostics (checks raylib and prints detected flags)
doctor: check-raylib

# Alias for convenience
raylib-check: check-raylib

# Help target
help:
	@echo "Presto Framework Mini - Minimal Demo"
	@echo ""
	@echo "Targets:"
	@echo "  all          - Build the demo (default)"
	@echo "  run          - Build and run the demo"
	@echo "  clean        - Remove build artifacts"
	@echo "  check-raylib - Check raylib installation"
	@echo "  install-raylib - Install raylib from source"
	@echo "  mac          - Build macOS binary (uses clang/frameworks)"
	@echo "  help         - Show this help message"
	@echo "  doctor       - Run environment checks (raylib detection)"
	@echo "  raylib-check - Alias for check-raylib"

# Windows build
# Configure for cross-compiling to Windows using MinGW
MINGW_CC = x86_64-w64-mingw32-gcc
MINGW_CFLAGS = -Wall -Wextra -std=c23 -O2 $(RAYLIB_CFLAGS)
MINGW_LDFLAGS = $(RAYLIB_LDFLAGS) -lwinmm -lgdi32 -lws2_32

.PHONY: windows
windows: directories $(WINDOWS_OUT)

$(WINDOWS_OUT): $(ALL_SRCS)
	@echo "Building Windows binary..."
	$(MINGW_CC) $(MINGW_CFLAGS) $^ -o $@ $(MINGW_LDFLAGS)
	@echo "✓ Built Windows binary: $@"

# macOS build
MAC_CC ?= clang

MAC_EXTRA_INCLUDES = -I/Library/Frameworks/raylib.framework/Headers
MAC_EXTRA_LIBS = -F/Library/Frameworks -framework raylib -framework Cocoa

MAC_CFLAGS = -Wall -Wextra -std=c23 -O2 $(RAYLIB_CFLAGS) $(MAC_EXTRA_INCLUDES)
MAC_LDFLAGS = $(RAYLIB_LDFLAGS) $(MAC_EXTRA_LIBS)

mac: directories $(BINDIR)/presto_mini_mac
$(BINDIR)/presto_mini_mac: $(ALL_SRCS)
	@echo "Building macOS binary..."
	$(MAC_CC) $(MAC_CFLAGS) $^ -o $@ $(MAC_LDFLAGS)
	@echo "✓ Built macOS binary: $@"	

.PHONY: mac

.PHONY: all build run clean install-raylib check-raylib doctor raylib-check help windows mac