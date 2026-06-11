#include "ui/ui.h"

#include <stdio.h>
#include <string.h>

#include "raylib.h"
#include "farm/crop.h"
#include "fishing/fishing.h"
#include "gametime/gametime.h"
#include "inventory/inventory.h"

/* ---- 像素框风格参数 ---- */
#define UI_PANEL_BG       Fade(BLACK, 0.55f)
#define UI_PANEL_BORDER   Fade(RAYWHITE, 0.35f)
#define UI_FONT_SIZE      20
#define UI_SMALL_FONT     10

/* 左上信息面板 */
#define PANEL_X      8
#define PANEL_Y      8
#define PANEL_W      252
#define PANEL_H      112
#define PANEL_PAD    10
#define PANEL_LINE_H 24

/* 底部种子栏 */
#define SLOT_SIZE    48
#define SLOT_GAP     10
#define SLOT_PAD     4
#define SLOT_MARGIN  14 /* 距屏幕底边 */

/* 浮动消息 */
#define MESSAGE_DURATION 2.5f

static char  s_message[64];
static float s_message_timer;

void ui_init(void)
{
}

void ui_shutdown(void)
{
}

void ui_update(float dt)
{
    if (s_message_timer > 0.0f) {
        s_message_timer -= dt;
    }
}

void ui_show_message(const char *text)
{
    snprintf(s_message, sizeof(s_message), "%s", text);
    s_message_timer = MESSAGE_DURATION;
}

static void draw_panel_box(Rectangle rect)
{
    DrawRectangleRec(rect, UI_PANEL_BG);
    DrawRectangleLinesEx(rect, 1.0f, UI_PANEL_BORDER);
}

static void draw_info_panel(const GameTime *time, const Inventory *inv)
{
    char text[96];
    int  x = PANEL_X + PANEL_PAD;
    int  y = PANEL_Y + PANEL_PAD;

    draw_panel_box((Rectangle){ PANEL_X, PANEL_Y, PANEL_W, PANEL_H });

    snprintf(text, sizeof(text), "Day %d  (%s %d)",
             time->day,
             gametime_season_name(gametime_get_season(time)),
             gametime_get_day_of_season(time));
    DrawText(text, x, y, UI_FONT_SIZE, RAYWHITE);

    snprintf(text, sizeof(text), "$ %d", inv->coins);
    DrawText(text, x, y + PANEL_LINE_H, UI_FONT_SIZE, GOLD);

    snprintf(text, sizeof(text), "Bag  C:%d  T:%d  Co:%d",
             inventory_get_crop(inv, CROP_CARROT),
             inventory_get_crop(inv, CROP_TOMATO),
             inventory_get_crop(inv, CROP_CORN));
    DrawText(text, x, y + PANEL_LINE_H * 2, UI_FONT_SIZE, LIGHTGRAY);

    snprintf(text, sizeof(text), "Fish Cr:%d Ca:%d Ba:%d Bo:%d",
             inventory_get_fish(inv, FISH_CRUCIAN),
             inventory_get_fish(inv, FISH_CARP),
             inventory_get_fish(inv, FISH_BASS),
             inventory_get_fish(inv, FISH_BOOT));
    DrawText(text, x, y + PANEL_LINE_H * 3, UI_FONT_SIZE, SKYBLUE);
}

static void draw_seed_bar(const Inventory *inv, CropType current_seed)
{
    const int total_w = CROP_TYPE_COUNT * SLOT_SIZE +
                        (CROP_TYPE_COUNT - 1) * SLOT_GAP;
    const int bar_x   = (SCREEN_WIDTH - total_w) / 2;
    const int bar_y   = SCREEN_HEIGHT - SLOT_SIZE - SLOT_MARGIN;

    for (int i = 0; i < CROP_TYPE_COUNT; ++i) {
        Rectangle slot = {
            (float)(bar_x + i * (SLOT_SIZE + SLOT_GAP)), (float)bar_y,
            SLOT_SIZE, SLOT_SIZE,
        };
        bool selected = (CropType)i == current_seed;
        char text[16];

        draw_panel_box(slot);
        if (selected) {
            DrawRectangleLinesEx(slot, 2.0f, GOLD);
        }
        crop_draw_icon((CropType)i, (Rectangle){
            slot.x + SLOT_PAD, slot.y + SLOT_PAD,
            SLOT_SIZE - SLOT_PAD * 2, SLOT_SIZE - SLOT_PAD * 2,
        });

        /* 槽位快捷键（左上）与种子持有数（右下） */
        snprintf(text, sizeof(text), "%d", i + 1);
        DrawText(text, (int)slot.x + 3, (int)slot.y + 2,
                 UI_SMALL_FONT, Fade(RAYWHITE, 0.8f));
        snprintf(text, sizeof(text), "x%d",
                 inventory_get_seed(inv, (CropType)i));
        DrawText(text,
                 (int)(slot.x + SLOT_SIZE) - MeasureText(text, UI_SMALL_FONT) - 3,
                 (int)(slot.y + SLOT_SIZE) - UI_SMALL_FONT - 2,
                 UI_SMALL_FONT, RAYWHITE);
    }

    DrawText("Space:Action  K:Sleep  B:Buy seed",
             bar_x + total_w + 16, bar_y + SLOT_SIZE - UI_FONT_SIZE / 2 - 12,
             UI_FONT_SIZE / 2 + 4, Fade(RAYWHITE, 0.6f));
}

static void draw_message(void)
{
    if (s_message_timer <= 0.0f || s_message[0] == '\0') {
        return;
    }
    int w = MeasureText(s_message, UI_FONT_SIZE);
    int x = (SCREEN_WIDTH - w) / 2;
    int y = SCREEN_HEIGHT - SLOT_SIZE - SLOT_MARGIN - 40;

    draw_panel_box((Rectangle){ (float)(x - 10), (float)(y - 5),
                                (float)(w + 20), UI_FONT_SIZE + 10 });
    DrawText(s_message, x, y, UI_FONT_SIZE, RAYWHITE);
}

void ui_draw(const GameTime *time, const Inventory *inv, CropType current_seed)
{
    draw_info_panel(time, inv);
    draw_seed_bar(inv, current_seed);
    draw_message();
    DrawFPS(SCREEN_WIDTH - 90, 8);
}
