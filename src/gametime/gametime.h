/*
 * gametime/gametime.h - 游戏时间系统（模块 C 底层，已实现）
 * 以实时秒推进游戏日：一天 = DAY_LENGTH_SECONDS 秒，DAYS_PER_SEASON 天一季。
 *
 * 与农田系统的衔接（模块 C 剩余工作，见 docs/HANDOFF.md）：
 * game_update 中调用 gametime_update，返回值 > 0 时触发
 * farm_on_day_passed（按天生长），替代现行的 farm_update 实时秒生长。
 */
#ifndef GAMETIME_GAMETIME_H
#define GAMETIME_GAMETIME_H

#include "core/types.h"

void gametime_init(GameTime *t);

/* 每帧调用，推进时间；返回本帧跨过的天数（通常 0 或 1） */
int gametime_update(GameTime *t, float dt);

/* 立即推进到次日清晨（睡觉/跳天用），day_timer 归零 */
void gametime_skip_to_next_day(GameTime *t);

Season      gametime_get_season(const GameTime *t);
int         gametime_get_day_of_season(const GameTime *t); /* 1..DAYS_PER_SEASON */
float       gametime_get_hour(const GameTime *t);          /* 当天时刻 0..24，供昼夜/作息扩展 */
const char *gametime_season_name(Season s);                /* 英文季节名（HUD 用） */

#endif /* GAMETIME_GAMETIME_H */
