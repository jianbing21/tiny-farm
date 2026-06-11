#include "title/title.h"

#include "raylib.h"
#include "core/config.h"

static float s_blink_timer = 0.0f;
#define BLINK_PERIOD 0.6f

bool title_update(float dt)
{
    s_blink_timer += dt;
    if (s_blink_timer >= BLINK_PERIOD * 2.0f) {
        s_blink_timer -= BLINK_PERIOD * 2.0f;
    }
    return IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER);
}

void title_draw(void)
{
    /* 深绿色渐变背景 */
    DrawRectangleGradientV(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT,
                           (Color){18, 48, 22, 255},
                           (Color){8, 24, 10, 255});

    /* 像素风大标题：白色阴影 + 主色 */
    const int   title_size = 72;
    const char *title      = "TinyFarm";
    int         tw         = MeasureText(title, title_size);
    int         tx         = (SCREEN_WIDTH - tw) / 2;
    int         ty         = SCREEN_HEIGHT / 2 - 120;

    DrawText(title, tx + 4, ty + 4, title_size, Fade(BLACK, 0.6f)); /* 阴影 */
    DrawText(title, tx,     ty,     title_size, (Color){210, 235, 140, 255});

    /* 副标题 */
    const char *sub  = "A tiny pixel farm";
    int         sw   = MeasureText(sub, 22);
    DrawText(sub, (SCREEN_WIDTH - sw) / 2, ty + title_size + 10,
             22, (Color){160, 200, 120, 200});

    /* 分割线 */
    DrawLine(SCREEN_WIDTH / 2 - 140, ty + title_size + 46,
             SCREEN_WIDTH / 2 + 140, ty + title_size + 46,
             Fade(RAYWHITE, 0.18f));

    /* 闪烁的"Press SPACE"提示 */
    if (s_blink_timer < BLINK_PERIOD) {
        const char *prompt = "Press SPACE to Start";
        int         pw     = MeasureText(prompt, 28);
        DrawText(prompt, (SCREEN_WIDTH - pw) / 2,
                 ty + title_size + 64, 28, RAYWHITE);
    }

    /* 操作速查 */
    const char *hint = "WASD:Move   Space:Action   K:Sleep   B:Buy seed   Esc:Quit";
    int         hw   = MeasureText(hint, 14);
    DrawText(hint, (SCREEN_WIDTH - hw) / 2,
             SCREEN_HEIGHT - 36, 14, Fade(RAYWHITE, 0.45f));

    /* 左右像素装饰 */
    const char *deco_left[]  = { "[~]", "[~~]", "[~]", "(~)", "[~~]", "[~]" };
    const char *deco_right[] = { ")(", ")~(", ")(", "~)(~", ")(", ")~(" };
    int deco_count = 6;
    int deco_x_l = 48;
    int deco_x_r = SCREEN_WIDTH - 80;
    int deco_y0  = SCREEN_HEIGHT / 2 - 80;

    for (int i = 0; i < deco_count; ++i) {
        int dy = deco_y0 + i * 30;
        DrawText(deco_left[i],  deco_x_l, dy, 18, Fade((Color){120, 210, 80, 255}, 0.5f));
        DrawText(deco_right[i], deco_x_r, dy, 18, Fade((Color){80, 180, 220, 255}, 0.5f));
    }
}
