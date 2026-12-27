CC = gcc
CXX = g++
PKG_CONFIG = pkg-config
TARGET = fsdash.exe
CPP_SRC = src/dashboard_values.cpp src/dashboard_ui.cpp src/main.cpp src/preview_demo.cpp
UI_SRC = ui/ui.c ui/ui_helpers.c ui/components/ui_comp_hook.c \
	$(wildcard ui/screens/*.c) \
	$(wildcard ui/images/*.c) \
	$(wildcard ui/fonts/*.c)

DEPS_DIR ?= deps
LOCAL_LVGL_DIR = $(DEPS_DIR)/lvgl
LOCAL_LV_DRIVERS_DIR = $(DEPS_DIR)/lv_drivers

ifneq ($(wildcard $(LOCAL_LVGL_DIR)/src),)
LVGL_SRC = $(shell find $(LOCAL_LVGL_DIR)/src -name '*.c')
LVGL_CFLAGS ?= -I$(LOCAL_LVGL_DIR)
LVGL_LIBS ?=
else
LVGL_SRC =
LVGL_CFLAGS ?= $(shell $(PKG_CONFIG) --cflags lvgl 2>/dev/null)
LVGL_LIBS ?= $(shell $(PKG_CONFIG) --libs lvgl 2>/dev/null || echo -llvgl)
endif

LV_DRIVERS_SRC = $(LOCAL_LV_DRIVERS_DIR)/sdl/sdl.c $(LOCAL_LV_DRIVERS_DIR)/sdl/sdl_common.c
LV_DRIVERS_CFLAGS = -I$(DEPS_DIR)

# DashDisplay provides main() and calls SDL_SetMainReady() itself.
ifdef SDL2_ROOT
SDL_CFLAGS = -I$(SDL2_ROOT)/include
SDL_LIBS = -L$(SDL2_ROOT)/lib -lSDL2
else
SDL_CFLAGS ?= $(filter-out -Dmain=SDL_main,$(shell $(PKG_CONFIG) --cflags sdl2 2>/dev/null))
SDL_LIBS ?= $(filter-out -lmingw32 -mwindows -lSDL2main,$(shell $(PKG_CONFIG) --libs sdl2 2>/dev/null || echo -lSDL2))
endif

OBJ = $(CPP_SRC:.cpp=.o) $(UI_SRC:.c=.o) $(LVGL_SRC:.c=.o) $(LV_DRIVERS_SRC:.c=.o)
DEP = $(OBJ:.o=.d)

INCLUDE = -Iinclude -I. -Iui $(LVGL_CFLAGS) $(LV_DRIVERS_CFLAGS) $(SDL_CFLAGS)
CFLAGS = -std=c11 -Wall $(INCLUDE) -DSDL_MAIN_HANDLED -DLV_CONF_INCLUDE_SIMPLE -DLV_DRV_CONF_INCLUDE_SIMPLE
CXXFLAGS = -std=c++20 -Wall $(INCLUDE) -DSDL_MAIN_HANDLED -DLV_CONF_INCLUDE_SIMPLE -DLV_DRV_CONF_INCLUDE_SIMPLE
LIBS = $(LVGL_LIBS) $(SDL_LIBS) -pthread

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -g -o $(TARGET) $(LIBS)

$(OBJ): lv_conf.h lv_drv_conf.h

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -MMD -MP -g -c $< -o $@

%.o: %.c
	$(CC) $(CFLAGS) -MMD -MP -g -c $< -o $@

clean:
	rm -f $(OBJ) $(DEP) $(TARGET)

-include $(DEP)
