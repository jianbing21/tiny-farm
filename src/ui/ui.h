/*
 * ui/ui.h - 界面层
 * 半透明面板（日期/金币/活跃槽信息）+ 底部 8 格热键栏 + 浮动消息提示。
 * 全部绘制在屏幕坐标系（renderer_end_world 之后调用），只读展示，不处理输入。
 */
#ifndef UI_UI_H
#define UI_UI_H

#include "core/types.h"

void ui_init(void);
void ui_shutdown(void);

void ui_update(float dt);

/* 每帧绘制 HUD（面板 + 热键栏 + 消息）*/
void ui_draw(const GameTime *time, const Inventory *inv);

/* 显示一条浮动消息，持续数秒后消失 */
void ui_show_message(const char *text);

#endif /* UI_UI_H */
