#include "render/camera.h"
#include "core/config.h"

#define CAMERA_FOLLOW_SPEED 8.0f /* 平滑跟随系数，越大越紧 */

static Camera2D s_camera;

void camera_init(void)
{
    s_camera.offset   = (Vector2){ SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f };
    s_camera.target   = (Vector2){ 0.0f, 0.0f };
    s_camera.rotation = 0.0f;
    s_camera.zoom     = RENDER_SCALE;
}

void camera_follow(Vector2 target, float dt)
{
    s_camera.target.x += (target.x - s_camera.target.x) * CAMERA_FOLLOW_SPEED * dt;
    s_camera.target.y += (target.y - s_camera.target.y) * CAMERA_FOLLOW_SPEED * dt;
}

Camera2D camera_get(void)
{
    return s_camera;
}
