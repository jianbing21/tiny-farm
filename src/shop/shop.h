/*
 * shop/shop.h - 交易系统
 * 出售箱：将物品栏所有可售物品变现（售价来自 item_sell_price）。
 * 商店小屋（建筑 cols 5-8 rows 9-10）：玩家朝建筑按动作键开启 UI，
 * 可购买种子。ShopContext 由 game.c 持有并传入各接口。
 */
#ifndef SHOP_SHOP_H
#define SHOP_SHOP_H

#include <stdbool.h>
#include "core/types.h"

/* ---- 出售箱 ---- */
bool shop_is_bin_at(Vector2 world);
int  shop_sell_all(Inventory *inv); /* 返回所得金币，背包为空返回 0 */

/* ---- 商店小屋 ---- */
/* 世界坐标所在格是否命中建筑（任意格均可开启商店）*/
bool shop_is_building_at(Vector2 world);

typedef struct ShopContext {
    bool is_open;
    int  cursor;        /* 商品列表游标 */
    int  scroll;        /* 可见区域起始索引 */
} ShopContext;

#define SHOP_ITEM_COUNT     12
#define SHOP_VISIBLE_ROWS   4   /* 面板中同时可见的商品行数 */

void shop_ctx_init(ShopContext *ctx);
bool shop_ctx_is_open(const ShopContext *ctx);
void shop_ctx_open(ShopContext *ctx);
void shop_ctx_close(ShopContext *ctx);

/* 读取输入并更新商店状态（购买/导航/关闭），返回反馈消息（NULL 表示无）*/
const char *shop_ctx_update(ShopContext *ctx, Inventory *inv);

/* 绘制商店覆层 UI（屏幕坐标，renderer_end_world 之后调用）*/
void shop_ctx_draw(const ShopContext *ctx, const Inventory *inv);

/* 绘制商店建筑（世界坐标，map_draw 之后调用）*/
void shop_draw_building(void);

/* 绘制出售箱（世界坐标，map_draw 之后调用）*/
void shop_draw_bin(void);

/* 测试辅助：按索引购买商品，成功返回 true */
bool shop_buy_item(Inventory *inv, int index);

#endif /* SHOP_SHOP_H */
