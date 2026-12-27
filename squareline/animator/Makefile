CC = gcc
CXX = g++
PKG_CONFIG = pkg-config
TARGET = build/fsdash.exe
CPP_SRC = main.cpp dashboard_ui.cpp dashboard/dashboard_values.cpp dashboard/preview_demo.cpp
UI_DIR = ../../ui
UI_SRC = $(addprefix ui/,$(shell cat $(UI_DIR)/filelist.txt))

# Resolve the shared sources without placing objects in their directories.
vpath dashboard/%.cpp ..
vpath ui/%.c ../..

DEPS_DIR = deps
LVGL_SRC = $(shell find $(DEPS_DIR)/lvgl/src -name '*.c')
LV_DRIVERS_SRC = $(DEPS_DIR)/lv_drivers/sdl/sdl.c $(DEPS_DIR)/lv_drivers/sdl/sdl_common.c

# DashDisplay provides main() and calls SDL_SetMainReady() itself.
ifdef SDL2_ROOT
SDL_CFLAGS = -I$(SDL2_ROOT)/include
SDL_LIBS = -L$(SDL2_ROOT)/lib -lSDL2
else
SDL_CFLAGS ?= $(filter-out -Dmain=SDL_main,$(shell $(PKG_CONFIG) --cflags sdl2 2>/dev/null))
SDL_LIBS ?= $(filter-out -lmingw32 -mwindows -lSDL2main,$(shell $(PKG_CONFIG) --libs sdl2 2>/dev/null || echo -lSDL2))
endif

OBJ = $(addprefix build/,$(CPP_SRC:.cpp=.o) $(UI_SRC:.c=.o) $(LVGL_SRC:.c=.o) $(LV_DRIVERS_SRC:.c=.o))
DEP = $(OBJ:.o=.d)

INCLUDE = -I. -I../dashboard -I$(UI_DIR) -I$(DEPS_DIR) -I$(DEPS_DIR)/lvgl $(SDL_CFLAGS)
CFLAGS = -std=c11 -Wall $(INCLUDE) -DSDL_MAIN_HANDLED -DLV_CONF_INCLUDE_SIMPLE -DLV_DRV_CONF_INCLUDE_SIMPLE
CXXFLAGS = -std=c++20 -Wall $(INCLUDE) -DSDL_MAIN_HANDLED -DLV_CONF_INCLUDE_SIMPLE -DLV_DRV_CONF_INCLUDE_SIMPLE
LIBS = $(SDL_LIBS) -pthread

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -g -o $(TARGET) $(LIBS)

$(OBJ): ../dashboard/lv_conf.h lv_drv_conf.h

build/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -MMD -MP -g -c $< -o $@

build/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -MMD -MP -g -c $< -o $@

clean:
	rm -f $(OBJ) $(DEP) $(TARGET)

-include $(DEP)
