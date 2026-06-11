/*
 * fishing/fishing.h - 钓鱼模块（模块 E）
 * 小游戏：面朝水域按动作键抛竿 → 等待条满 → 咬钩按空格收杆 → 获鱼。
 * fish_get_def：鱼类定义表（可被 shop/test 模块访问）。
 * FishingContext：完整状态机，调用方持有并传入 update/draw。
 */
#ifndef FISHING_FISHING_H
#define FISHING_FISHING_H

#include <stdbool.h>
#include "core/types.h"

/* ---- 鱼类定义 ---- */
typedef struct FishDef {
    const char *name;
    int         sell_price; /* 金币；破靴子为 0 */
    int         weight;     /* 随机权重，总和 100 */
} FishDef;

const FishDef *fish_get_def(FishType type);

/* ---- 钓鱼状态机 ---- */
typedef enum FishingPhase {
    FISH_PHASE_IDLE = 0,
    FISH_PHASE_WAITING, /* 等待咬钩（进度条动画） */
    FISH_PHASE_BITE,    /* 咬钩！按动作键收杆 */
    FISH_PHASE_REEL,    /* 收杆中（短动画） */
} FishingPhase;

typedef struct FishingContext {
    FishingPhase phase;
    float        timer;       /* 当前阶段已流逝时间（秒） */
    float        wait_target; /* WAITING 阶段目标时长（随机） */
    FishType     pending_fish;
} FishingContext;

void        fishing_init(FishingContext *ctx);
void        fishing_try_start(FishingContext *ctx); /* 面朝水域按动作键调用 */
bool        fishing_is_active(const FishingContext *ctx); /* 非 IDLE 返回 true */

/* 每帧调用（active 时）；action_pressed = 动作键本帧是否刚按下。
 * 返回值：需要显示的消息字符串，NULL 表示无消息。*/
const char *fishing_update(FishingContext *ctx, bool action_pressed,
                            float dt, Inventory *inv);

/* 在 renderer_end_world 之后（屏幕坐标系）绘制迷你游戏 UI */
void        fishing_draw(const FishingContext *ctx);

#endif /* FISHING_FISHING_H */
