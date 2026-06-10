/*
 * render/renderer.h - 渲染器
 * 负责窗口生命周期与每帧渲染的开始/结束，业务模块在
 * begin_world/end_world 之间用世界坐标绘制。
 */
#ifndef RENDER_RENDERER_H
#define RENDER_RENDERER_H

void renderer_init(void);        /* 创建窗口并初始化摄像机 */
void renderer_shutdown(void);
void renderer_begin_frame(void); /* 开始一帧并清屏 */
void renderer_begin_world(void); /* 进入世界坐标系（应用摄像机） */
void renderer_end_world(void);
void renderer_end_frame(void);

#endif /* RENDER_RENDERER_H */
