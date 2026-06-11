/*
 * ui/ui.h - 界面层（模块 D 骨架）
 * 当前为文本版 HUD（日期/季节/金币/种子/库存），集成后替代 game.c 的
 * draw_debug_hud。模块 D 在此基础上做图形化工具栏与售卖界面，
 * 实施步骤见 docs/HANDOFF.md。
 * 约定：UI 全部绘制在屏幕坐标系（renderer_end_world 之后调用）。
 */
#ifndef UI_UI_H
#define UI_UI_H

#include "core/types.h"

void ui_init(void);     /* 预留：加载 UI 纹理/字体（当前为空） */
void ui_shutdown(void); /* 预留：与 ui_init 配对 */

/* 每帧绘制 HUD；只读展示，不处理输入 */
void ui_draw(const GameTime *time, const Inventory *inv, CropType current_seed);

#endif /* UI_UI_H */
