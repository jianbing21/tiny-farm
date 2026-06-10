#include "render/renderer.h"

#include "raylib.h"
#include "core/config.h"
#include "render/camera.h"

void renderer_init(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, GAME_TITLE);
    SetTargetFPS(TARGET_FPS);
    SetExitKey(KEY_NULL); /* 退出逻辑由 input 模块统一管理 */
    camera_init();
}

void renderer_shutdown(void)
{
    CloseWindow();
}

void renderer_begin_frame(void)
{
    BeginDrawing();
    ClearBackground(BLACK);
}

void renderer_begin_world(void)
{
    BeginMode2D(camera_get());
}

void renderer_end_world(void)
{
    EndMode2D();
}

void renderer_end_frame(void)
{
    EndDrawing();
}
