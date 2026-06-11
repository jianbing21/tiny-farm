# TinyFarm 构建系统
# 用法：
#   make        构建
#   make run    构建并运行
#   make clean  清理产物
#
# 工具链默认指向 ../tools/w64devkit，可用 TOOLCHAIN=<路径> 覆盖；
# 若 gcc 已在 PATH 中，可用 make CC=gcc。

TOOLCHAIN ?= ../tools/w64devkit/bin
CC        := $(TOOLCHAIN)/gcc

SRC_DIR    := src
BUILD_DIR  := build
RAYLIB_DIR := vendor/raylib

TARGET := $(BUILD_DIR)/tinyfarm.exe

SRCS := $(wildcard $(SRC_DIR)/*.c) $(wildcard $(SRC_DIR)/*/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

CFLAGS  := -std=c99 -Wall -Wextra -MMD -MP \
           -I$(SRC_DIR) -I$(RAYLIB_DIR)/include
LDFLAGS := -L$(RAYLIB_DIR)/lib -lraylib -lopengl32 -lgdi32 -lwinmm -static

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# 从项目根运行，保证 assets/ 相对路径正确
run: all
	./$(TARGET)

# 逻辑层单元测试（不开窗口），改动 farm/gametime/inventory 后必跑
TEST_TARGET := $(BUILD_DIR)/test_logic.exe

test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): tests/test_logic.c $(filter-out $(BUILD_DIR)/main.o,$(OBJS))
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

clean:
	rm -rf $(BUILD_DIR)

-include $(DEPS)

.PHONY: all run test clean
