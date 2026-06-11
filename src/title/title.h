/*
 * title/title.h - 标题/开场菜单画面
 */
#ifndef TITLE_TITLE_H
#define TITLE_TITLE_H

#include <stdbool.h>

typedef enum TitleChoice {
    TITLE_NONE = 0,   /* 尚未选择 */
    TITLE_CONTINUE,   /* 继续存档 */
    TITLE_NEW_GAME,   /* 新游戏 */
} TitleChoice;

/* 传入是否有存档，以决定显示哪些选项 */
void        title_init(bool has_save);

/* 每帧调用；返回玩家的选择（TITLE_NONE 表示尚未确认） */
TitleChoice title_update(float dt);

/* 全屏绘制标题画面（在 renderer_begin_frame/end_frame 之间调用） */
void        title_draw(void);

#endif /* TITLE_TITLE_H */
