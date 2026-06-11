/*
 * inventory/inventory.h - 背包与金币（模块 D 底层，已实现）
 * 纯数据操作，不依赖渲染/输入；售卖流程由模块 D 实现：
 * 遍历 crops，按 crop_get_def()->sell_price 换算金币（见 docs/HANDOFF.md）。
 * farm.c 的 s_harvest 临时计数应迁移至此（farm_interact 增加 Inventory* 参数）。
 */
#ifndef INVENTORY_INVENTORY_H
#define INVENTORY_INVENTORY_H

#include <stdbool.h>
#include "core/types.h"

void inventory_init(Inventory *inv);

void inventory_add_crop(Inventory *inv, CropType type, int count);
/* 数量不足时不扣除并返回 false */
bool inventory_remove_crop(Inventory *inv, CropType type, int count);
int  inventory_get_crop(const Inventory *inv, CropType type);

void inventory_add_seed(Inventory *inv, CropType type, int count);
/* 数量不足时不扣除并返回 false（播种时调用） */
bool inventory_remove_seed(Inventory *inv, CropType type, int count);
int  inventory_get_seed(const Inventory *inv, CropType type);

void inventory_add_coins(Inventory *inv, int amount);
/* 金币不足时不扣除并返回 false（买种子用） */
bool inventory_spend_coins(Inventory *inv, int amount);

/* 鱼类（模块 E） */
void inventory_add_fish(Inventory *inv, FishType type, int count);
bool inventory_remove_fish(Inventory *inv, FishType type, int count);
int  inventory_get_fish(const Inventory *inv, FishType type);

#endif /* INVENTORY_INVENTORY_H */
