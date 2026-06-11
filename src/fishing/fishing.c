#include "fishing/fishing.h"

#include <stddef.h>

#include "raylib.h"
#include "core/config.h"
#include "inventory/inventory.h"
#include "item/item.h"

/* ---- 鱼类定义表 ---- */
static const FishDef s_fish_defs[FISH_TYPE_COUNT] = {
    [FISH_CRUCIAN] = { "Crucian",  15, 50 },
    [FISH_CARP]    = { "Carp",     35, 30 },
    [FISH_BASS]    = { "Bass",     70, 15 },
    [FISH_BOOT]    = { "Old Boot",  0,  5 },
};

const FishDef *fish_get_def(FishType type)
{
    return &s_fish_defs[type];
}

/* 按权重随机选一种鱼（总权重 100） */
static FishType pick_fish(void)
{
    int roll = GetRandomValue(1, 100);
    int cum  = 0;

    for (int i = 0; i < FISH_TYPE_COUNT; ++i) {
        cum += s_fish_defs[i].weight;
        if (roll <= cum) {
            return (FishType)i;
        }
    }
    return FISH_CRUCIAN;
}

/* ---- 状态机 ---- */

void fishing_init(FishingContext *ctx)
{
    ctx->phase        = FISH_PHASE_IDLE;
    ctx->timer        = 0.0f;
    ctx->wait_target  = 0.0f;
    ctx->pending_fish = FISH_CRUCIAN;
}

void fishing_try_start(FishingContext *ctx)
{
    if (ctx->phase != FISH_PHASE_IDLE) {
        return;
    }
    ctx->phase       = FISH_PHASE_WAITING;
    ctx->timer       = 0.0f;
    ctx->wait_target = GetRandomValue(
        (int)(FISHING_WAIT_MIN * 10),
        (int)(FISHING_WAIT_MAX * 10)) * 0.1f;
}

bool fishing_is_active(const FishingContext *ctx)
{
    return ctx->phase != FISH_PHASE_IDLE;
}

const char *fishing_update(FishingContext *ctx, bool action_pressed,
                            float dt, Inventory *inv)
{
    switch (ctx->phase) {
    case FISH_PHASE_IDLE:
        return NULL;

    case FISH_PHASE_WAITING:
        ctx->timer += dt;
        if (ctx->timer >= ctx->wait_target) {
            ctx->phase        = FISH_PHASE_BITE;
            ctx->timer        = 0.0f;
            ctx->pending_fish = pick_fish();
        }
        return NULL;

    case FISH_PHASE_BITE:
        if (action_pressed) {
            ctx->phase = FISH_PHASE_REEL;
            ctx->timer = 0.0f;
            return NULL;
        }
        ctx->timer += dt;
        if (ctx->timer >= FISHING_BITE_WINDOW) {
            ctx->phase = FISH_PHASE_IDLE;
            return "Fish got away!";
        }
        return NULL;

    case FISH_PHASE_REEL:
        ctx->timer += dt;
        if (ctx->timer >= FISHING_REEL_TIME) {
            FishType f = ctx->pending_fish;
            ctx->phase = FISH_PHASE_IDLE;
            inventory_add_item(inv, item_from_fish(f), 1);
            if (fish_get_def(f)->sell_price > 0) {
                return TextFormat("Caught a %s! (+1)", fish_get_def(f)->name);
            } else {
                return TextFormat("Caught a %s...", fish_get_def(f)->name);
            }
        }
        return NULL;
    }
    return NULL;
}

/* ---- 迷你游戏 UI（屏幕坐标系）---- */

/* 进度条左上角位置：屏幕水平居中，顶部留白 */
#define BAR_X ((SCREEN_WIDTH  - FISHING_BAR_W) / 2)
#define BAR_Y 44

static void draw_bar_bg(void)
{
    DrawRectangle(BAR_X - 2, BAR_Y - 2,
                  FISHING_BAR_W + 4, FISHING_BAR_H + 4,
                  Fade(BLACK, 0.6f));
    DrawRectangle(BAR_X, BAR_Y, FISHING_BAR_W, FISHING_BAR_H,
                  Fade(DARKGRAY, 0.8f));
}

void fishing_draw(const FishingContext *ctx)
{
    if (ctx->phase == FISH_PHASE_IDLE) {
        return;
    }

    draw_bar_bg();

    switch (ctx->phase) {
    case FISH_PHASE_WAITING: {
        float fill = ctx->wait_target > 0.0f
                     ? ctx->timer / ctx->wait_target : 0.0f;
        int   fw   = (int)(FISHING_BAR_W * fill);
        DrawRectangle(BAR_X, BAR_Y, fw, FISHING_BAR_H, SKYBLUE);
        DrawText("Fishing...", BAR_X, BAR_Y - 20, 16, Fade(RAYWHITE, 0.85f));
        break;
    }
    case FISH_PHASE_BITE: {
        /* 剩余时间越少，条越短；边框闪烁 */
        float remain = 1.0f - ctx->timer / FISHING_BITE_WINDOW;
        int   fw     = (int)(FISHING_BAR_W * remain);
        DrawRectangle(BAR_X, BAR_Y, FISHING_BAR_W, FISHING_BAR_H,
                      Fade(RED, 0.35f));
        DrawRectangle(BAR_X, BAR_Y, fw, FISHING_BAR_H, ORANGE);

        /* 边框随时间闪烁 */
        float alpha = 0.5f + 0.5f * (float)((int)(ctx->timer * 6) % 2);
        DrawRectangleLinesEx(
            (Rectangle){ BAR_X - 2, BAR_Y - 2,
                         FISHING_BAR_W + 4, FISHING_BAR_H + 4 },
            2.0f, Fade(YELLOW, alpha));

        DrawText("!!! BITE !!! Press Space",
                 BAR_X, BAR_Y - 20, 16, YELLOW);
        break;
    }
    case FISH_PHASE_REEL:
        DrawRectangle(BAR_X, BAR_Y, FISHING_BAR_W, FISHING_BAR_H, GREEN);
        DrawText("Reeling...", BAR_X, BAR_Y - 20, 16, GREEN);
        break;

    default:
        break;
    }
}
