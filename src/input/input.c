#include "input/input.h"

void input_update(void)
{
    /* raylib 在 EndDrawing 时自动轮询输入，此处预留：
     * 后续接入改键配置、手柄轴采集时在此处理。 */
}

Vector2 input_get_move_axis(void)
{
    Vector2 axis = { 0.0f, 0.0f };

    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    axis.y -= 1.0f;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  axis.y += 1.0f;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  axis.x -= 1.0f;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) axis.x += 1.0f;

    /* 对角线移动归一化，保证速度一致 */
    if (axis.x != 0.0f && axis.y != 0.0f) {
        axis.x *= 0.70710678f;
        axis.y *= 0.70710678f;
    }
    return axis;
}

bool input_action_pressed(void)
{
    return IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_J);
}

int input_get_seed_selection(void)
{
    for (int i = 0; i < 9; ++i) {
        if (IsKeyPressed(KEY_ONE + i)) {
            return i;
        }
    }
    return -1;
}

bool input_sleep_pressed(void)
{
    return IsKeyPressed(KEY_K);
}

bool input_buy_pressed(void)
{
    return IsKeyPressed(KEY_B);
}

bool input_should_quit(void)
{
    return WindowShouldClose() || IsKeyPressed(KEY_ESCAPE);
}
