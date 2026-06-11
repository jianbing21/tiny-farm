/*
 * ui/ui.h - 界面层（模块 D）
 * 简约像素框风格：半透明面板（日期/金币/背包）+ 底部种子栏
 * （图标取自 crops.png 成熟形态）+ 浮动消息提示。
 * 约定：UI 全部绘制在屏幕坐标系（renderer_end_world 之后调用），
 * 只读展示与消息显示，不处理输入。
 */
#ifndef UI_UI_H
#define UI_UI_H

#include "core/types.h"

void ui_init(void);     /* 预留：加载 UI 专用纹理/字体（当前为空） */
void ui_shutdown(void); /* 预留：与 ui_init 配对 */

void ui_update(float dt); /* 每帧调用：推进消息提示计时 */

/* 每帧绘制 HUD（面板 + 种子栏 + 消息） */
void ui_draw(const GameTime *time, const Inventory *inv, CropType current_seed);

/* 显示一条浮动消息（出售/购买反馈），持续数秒后消失 */
void ui_show_message(const char *text);

#endif /* UI_UI_H */
