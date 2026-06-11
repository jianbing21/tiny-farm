#include "title/title.h"

#include "raylib.h"
#include "core/config.h"

static float s_blink_timer = 0.0f;
static bool  s_has_save    = false;
static int   s_cursor      = 0; /* 0=Continue, 1=New Game（无存档时固定 0=Start）*/

#define BLINK_PERIOD 0.6f

void title_init(bool has_save)
{
    s_has_save    = has_save;
    s_cursor      = 0;
    s_blink_timer = 0.0f;
}

TitleChoice title_update(float dt)
{
    s_blink_timer += dt;
    if (s_blink_timer >= BLINK_PERIOD * 2.0f) {
        s_blink_timer -= BLINK_PERIOD * 2.0f;
    }

    if (s_has_save) {
        /* 上下键切换选项 */
        if (IsKeyPressed(KEY_UP)   || IsKeyPressed(KEY_W)) s_cursor = 0;
        if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) s_cursor = 1;

        if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
            return s_cursor == 0 ? TITLE_CONTINUE : TITLE_NEW_GAME;
        }
    } else {
        if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
            return TITLE_NEW_GAME;
        }
    }
    return TITLE_NONE;
}

/* 绘制一个菜单选项，selected 时高亮 */
static void draw_menu_item(const char *text, int cx, int y,
                           bool selected, bool blink_on)
{
    int   sz    = 28;
    int   w     = MeasureText(text, sz);
    int   x     = cx - w / 2;
    Color col   = selected ? RAYWHITE : Fade(RAYWHITE, 0.45f);

    if (selected && blink_on) {
        /* 选中项左右各画一个像素箭头 */
        DrawText(">", x - 22, y, sz, GOLD);
        DrawText("<", x + w + 6, y, sz, GOLD);
    }
    DrawText(text, x, y, sz, col);
}

void title_draw(void)
{
    /* 深绿渐变背景 */
    DrawRectangleGradientV(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT,
                           (Color){18, 48, 22, 255},
                           (Color){8, 24, 10, 255});

    /* 大标题 */
    const int   title_size = 72;
    const char *title      = "TinyFarm";
    int         tw         = MeasureText(title, title_size);
    int         tx         = (SCREEN_WIDTH - tw) / 2;
    int         ty         = SCREEN_HEIGHT / 2 - 140;

    DrawText(title, tx + 4, ty + 4, title_size, Fade(BLACK, 0.6f));
    DrawText(title, tx,     ty,     title_size, (Color){210, 235, 140, 255});

    /* 副标题 */
    const char *sub = "A tiny pixel farm";
    int         sw  = MeasureText(sub, 22);
    DrawText(sub, (SCREEN_WIDTH - sw) / 2, ty + title_size + 8,
             22, (Color){160, 200, 120, 200});

    /* 分割线 */
    int line_y = ty + title_size + 46;
    DrawLine(SCREEN_WIDTH / 2 - 140, line_y,
             SCREEN_WIDTH / 2 + 140, line_y,
             Fade(RAYWHITE, 0.18f));

    bool blink_on = s_blink_timer < BLINK_PERIOD;
    int  menu_cx  = SCREEN_WIDTH / 2;
    int  menu_y0  = line_y + 24;

    if (s_has_save) {
        draw_menu_item("Continue",  menu_cx, menu_y0,      s_cursor == 0, blink_on);
        draw_menu_item("New Game",  menu_cx, menu_y0 + 44, s_cursor == 1, blink_on);
        DrawText("W/S or Arrow keys to select, Space/Enter to confirm",
                 (SCREEN_WIDTH - MeasureText("W/S or Arrow keys to select, Space/Enter to confirm", 13)) / 2,
                 menu_y0 + 106, 13, Fade(RAYWHITE, 0.38f));
    } else {
        /* 无存档：只显示 Start，带闪烁 */
        if (blink_on) {
            const char *prompt = "Press SPACE to Start";
            int         pw     = MeasureText(prompt, 28);
            DrawText(prompt, (SCREEN_WIDTH - pw) / 2, menu_y0, 28, RAYWHITE);
        }
    }

    /* 操作速查 */
    const char *hint = "WASD:Move   Space:Action   K:Sleep   B:Buy seed   Esc:Quit";
    DrawText(hint,
             (SCREEN_WIDTH - MeasureText(hint, 14)) / 2,
             SCREEN_HEIGHT - 36, 14, Fade(RAYWHITE, 0.45f));

    /* 左右像素装饰 */
    const char *deco_l[] = { "[~]", "[~~]", "[~]", "(~)", "[~~]", "[~]" };
    const char *deco_r[] = { ")(", ")~(", ")(", "~)(~", ")(", ")~(" };
    int deco_y0 = SCREEN_HEIGHT / 2 - 80;
    for (int i = 0; i < 6; ++i) {
        int dy = deco_y0 + i * 30;
        DrawText(deco_l[i], 48,              dy, 18, Fade((Color){120, 210,  80, 255}, 0.5f));
        DrawText(deco_r[i], SCREEN_WIDTH-80, dy, 18, Fade((Color){ 80, 180, 220, 255}, 0.5f));
    }
}
