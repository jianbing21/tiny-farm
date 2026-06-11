/*
 * input/input.h - 输入抽象层
 * 业务模块禁止直接调用 raylib 按键 API，统一经由本接口获取输入语义，
 * 便于后续支持改键、手柄。
 */
#ifndef INPUT_INPUT_H
#define INPUT_INPUT_H

#include <stdbool.h>
#include "raylib.h"

void    input_update(void);         /* 每帧调用一次，采集输入状态 */
Vector2 input_get_move_axis(void);  /* 移动向量，已归一化，分量 -1..1 */
bool    input_action_pressed(void); /* 动作键：上下文农耕操作 */
/* 数字键 1-8 切换物品栏槽位：返回 0..INV_SLOTS-1，未按返回 -1 */
int     input_get_slot_selection(void);
bool    input_sleep_pressed(void);  /* 睡觉键（K）：跳到次日 */

/* 菜单导航（商店 UI 使用）*/
bool    input_menu_up(void);        /* W / ↑ */
bool    input_menu_down(void);      /* S / ↓ */

/* ESC 由 game.c 根据上下文处理，此处仅暴露窗口关闭信号 */
bool    input_should_quit(void);    /* WindowShouldClose() */

#endif /* INPUT_INPUT_H */
