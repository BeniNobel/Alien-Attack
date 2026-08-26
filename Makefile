CMAKE ?= cmake
BUILD_DIR ?= build

# Homebrew's versioned SFML formula is keg-only. Use its stable prefix when
# available; other platforms can rely on CMake's normal package search or set
# CMAKE_PREFIX_PATH explicitly.
CMAKE_PREFIX_PATH ?= $(shell brew --prefix sfml@2 2>/dev/null)
CMAKE_CONFIGURE_ARGS = $(if $(CMAKE_PREFIX_PATH),-DCMAKE_PREFIX_PATH="$(CMAKE_PREFIX_PATH)")

.PHONY: all configure clean

all: configure
	$(CMAKE) --build $(BUILD_DIR)

configure:
	$(CMAKE) -S . -B $(BUILD_DIR) $(CMAKE_CONFIGURE_ARGS)

clean:
	$(CMAKE) -E rm -rf $(BUILD_DIR)
