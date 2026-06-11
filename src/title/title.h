/*
 * title/title.h - 标题/开场菜单画面
 */
#ifndef TITLE_TITLE_H
#define TITLE_TITLE_H

#include <stdbool.h>

/* 每帧调用；按 Space/Enter 时返回 true（切换到游戏） */
bool title_update(float dt);

/* 全屏绘制标题画面（在 renderer_begin_frame/end_frame 之间调用） */
void title_draw(void);

#endif /* TITLE_TITLE_H */
