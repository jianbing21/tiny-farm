/*
 * render/camera.h - 2D 摄像机
 * 负责视角跟随与缩放，业务模块只需提供跟随目标。
 */
#ifndef RENDER_CAMERA_H
#define RENDER_CAMERA_H

#include "raylib.h"

void     camera_init(void);
void     camera_follow(Vector2 target, float dt); /* 平滑跟随目标点 */
Camera2D camera_get(void);

#endif /* RENDER_CAMERA_H */
