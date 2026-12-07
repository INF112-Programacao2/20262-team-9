# Build principal via GNU Make. O CMake e usado apenas para compilar a SFML
# baixada do projeto upstream quando nao houver uma instalacao local.

.DEFAULT_GOAL := all

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -MMD -MP
GIT      ?= git
CMAKE    ?= cmake

SFML_VERSION := 3.1.0
SFML_REPOSITORY := https://github.com/SFML/SFML.git

ifeq ($(OS),Windows_NT)
PLATFORM_DIR := windows
SFML_ROOT ?= libs/SFML
TARGET := executavel.exe
SFML_PLATFORM_LIBS := -lopengl32 -lwinmm -lgdi32
RUNTIME_LINK_FLAGS := -static-libgcc -static-libstdc++
else
PLATFORM_DIR := linux
SFML_ROOT ?= libs/SFML-linux
TARGET := executavel
SFML_PLATFORM_LIBS := -lX11 -lXrandr -lXcursor -lXi -ludev -lGL
RUNTIME_LINK_FLAGS :=
endif

BUILD_ROOT := build/$(PLATFORM_DIR)

SFML_LOCAL_HEADER := $(wildcard $(SFML_ROOT)/include/SFML/Graphics.hpp)
SFML_LOCAL_LIBRARY := $(wildcard $(SFML_ROOT)/lib/libsfml-graphics.*) $(wildcard $(SFML_ROOT)/lib64/libsfml-graphics.*)

ifeq ($(and $(SFML_LOCAL_HEADER),$(SFML_LOCAL_LIBRARY)),)
SFML_ROOT := $(BUILD_ROOT)/_deps/sfml-install
SFML_SOURCE_DIR := build/_deps/SFML
SFML_BUILD_DIR := $(BUILD_ROOT)/_deps/sfml-build
SFML_CONFIG = $(SFML_ROOT)/$(SFML_LIBDIR)/cmake/SFML/SFMLConfig.cmake
SFML_DEPENDENCY = $(SFML_CONFIG)
else
SFML_DEPENDENCY :=
endif

# Pasta das bibliotecas: o CMake usa "lib64" em varias distros (Arch, Fedora...) e "lib" no Debian/Windows.
# Usa lib64 se for onde a SFML ja esta instalada; senao "lib" (builds novos sao forcados para "lib" abaixo).
SFML_LIBDIR := $(if $(wildcard $(SFML_ROOT)/lib64/libsfml-graphics.*),lib64,lib)

SFML_CXXFLAGS := -I$(SFML_ROOT)/include
SFML_LIBS := -L$(SFML_ROOT)/$(SFML_LIBDIR) -lsfml-graphics -lsfml-window -lsfml-system \
             $(SFML_PLATFORM_LIBS)

INCLUDES := -Iinclude -Iinclude/item -Iinclude/loja -Iinclude/social \
            -Iinclude/usuario -Iinclude/persistencia $(SFML_CXXFLAGS)

SRCS := main.cpp $(wildcard src/*/*.cpp)
OBJS := $(patsubst %.cpp,$(BUILD_ROOT)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

ifeq ($(OS),Windows_NT)
RUNTIME_PATH := set "PATH=$(subst /,\,$(abspath $(SFML_ROOT)/bin));%PATH%" &&
RUN_COMMAND := .\$(TARGET)
HEADLESS_COMMAND := .\$(TARGET) exemplos\entrada_exemplo.txt saida.txt
else
RUNTIME_PATH := LD_LIBRARY_PATH="$(abspath $(SFML_ROOT)/$(SFML_LIBDIR)):$${LD_LIBRARY_PATH}"
RUN_COMMAND := ./$(TARGET)
HEADLESS_COMMAND := ./$(TARGET) exemplos/entrada_exemplo.txt saida.txt
endif

all: $(TARGET)

sfml: $(SFML_DEPENDENCY)
	@echo SFML pronta em $(SFML_ROOT)

ifneq ($(SFML_DEPENDENCY),)
$(SFML_CONFIG):
ifeq ($(OS),Windows_NT)
	@if not exist "build\_deps" mkdir "build\_deps"
	@if not exist "$(subst /,\,$(SFML_SOURCE_DIR))" $(GIT) clone --depth 1 --branch $(SFML_VERSION) $(SFML_REPOSITORY) "$(SFML_SOURCE_DIR)"
else
	@mkdir -p build/_deps
	@if [ ! -d "$(SFML_SOURCE_DIR)" ]; then \
		$(GIT) clone --depth 1 --branch $(SFML_VERSION) $(SFML_REPOSITORY) "$(SFML_SOURCE_DIR)"; \
	fi
endif
	$(CMAKE) -S "$(SFML_SOURCE_DIR)" -B "$(SFML_BUILD_DIR)" -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$(abspath $(SFML_ROOT))" -DCMAKE_INSTALL_LIBDIR=lib -DBUILD_SHARED_LIBS=ON -DSFML_BUILD_AUDIO=OFF -DSFML_BUILD_NETWORK=OFF -DSFML_BUILD_EXAMPLES=OFF -DSFML_BUILD_TEST_SUITE=OFF
	$(CMAKE) --build "$(SFML_BUILD_DIR)" --target install --config Release --parallel
endif

ifneq ($(SFML_DEPENDENCY),)
$(OBJS): | $(SFML_DEPENDENCY)
endif

$(TARGET): $(OBJS) $(SFML_DEPENDENCY)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@ $(SFML_LIBS) $(RUNTIME_LINK_FLAGS)

$(BUILD_ROOT)/%.o: %.cpp
ifeq ($(OS),Windows_NT)
	@if not exist "$(subst /,\,$(@D))" mkdir "$(subst /,\,$(@D))"
else
	@mkdir -p "$(@D)"
endif
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

run: $(TARGET)
ifeq ($(OS),Windows_NT)
	$(RUNTIME_PATH) $(RUN_COMMAND)
else
	$(RUNTIME_PATH) $(RUN_COMMAND)
endif

headless: $(TARGET)
	$(RUNTIME_PATH) $(HEADLESS_COMMAND)

clean:
ifeq ($(OS),Windows_NT)
	@if exist build rmdir /s /q build
	@if exist "$(TARGET)" del /q "$(TARGET)"
else
	rm -rf build $(TARGET)
endif

-include $(DEPS)

.PHONY: all sfml run headless clean
