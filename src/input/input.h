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
int     input_get_seed_selection(void); /* 数字键选择种子：返回槽位 0..8，未按返回 -1 */
bool    input_sleep_pressed(void);  /* 睡觉键（K）：跳到次日 */
bool    input_buy_pressed(void);    /* 买种键（B）：购买当前选中种子 x1 */
bool    input_should_quit(void);    /* 是否请求退出游戏 */

#endif /* INPUT_INPUT_H */
