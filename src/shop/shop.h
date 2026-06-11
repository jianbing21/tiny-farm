/*
 * shop/shop.h - 交易系统（出售箱 + 买种子）
 * 出售箱固定在 SHIPPING_BIN_COL/ROW（config.h）；玩家目标格对准它
 * 按动作键即全部卖出背包作物。买种子用 B 键（input_buy_pressed），
 * 价格均来自 crop_get_def 的 sell_price/seed_price。
 * 将来接入 NPC 商店时，本模块扩展为通用交易接口。
 */
#ifndef SHOP_SHOP_H
#define SHOP_SHOP_H

#include <stdbool.h>
#include "core/types.h"

/* 世界坐标所在格是否出售箱 */
bool shop_is_bin_at(Vector2 world);

/* 卖出背包中全部作物，返回所得金币（背包为空返回 0） */
int shop_sell_all(Inventory *inv);

/* 购买一份指定种子；金币不足返回 false */
bool shop_buy_seed(Inventory *inv, CropType type);

/* 在世界坐标系绘制出售箱（map_draw 之后、player_draw 之前） */
void shop_draw_bin(void);

#endif /* SHOP_SHOP_H */
