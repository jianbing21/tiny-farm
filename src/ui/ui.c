#include "ui/ui.h"

#include <stdio.h>

#include "raylib.h"
#include "farm/crop.h"
#include "gametime/gametime.h"
#include "inventory/inventory.h"

/* 文本 HUD 布局 */
#define UI_MARGIN_X   10
#define UI_LINE_START 34
#define UI_LINE_STEP  24
#define UI_FONT_SIZE  20

void ui_init(void)
{
    /* TODO(模块 D)：加载图形化 UI 素材（工具栏底图、金币图标等） */
}

void ui_shutdown(void)
{
}

static void draw_line(int line, const char *text)
{
    DrawText(text, UI_MARGIN_X, UI_LINE_START + line * UI_LINE_STEP,
             UI_FONT_SIZE, RAYWHITE);
}

void ui_draw(const GameTime *time, const Inventory *inv, CropType current_seed)
{
    char text[160];

    snprintf(text, sizeof(text), "Day %d  (%s %d)",
             time->day,
             gametime_season_name(gametime_get_season(time)),
             gametime_get_day_of_season(time));
    draw_line(0, text);

    snprintf(text, sizeof(text), "Coins: %d", inv->coins);
    draw_line(1, text);

    snprintf(text, sizeof(text), "Seed [1-3]: %s",
             crop_get_def(current_seed)->name);
    draw_line(2, text);

    snprintf(text, sizeof(text), "Bag  Carrot:%d  Tomato:%d  Corn:%d",
             inventory_get_crop(inv, CROP_CARROT),
             inventory_get_crop(inv, CROP_TOMATO),
             inventory_get_crop(inv, CROP_CORN));
    draw_line(3, text);

    DrawFPS(UI_MARGIN_X, 10);
}
