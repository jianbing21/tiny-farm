/*
 * inventory/inventory.h - 8 格热键栏物品管理
 * 玩家自由决定每格放什么（种子/作物/鱼均为 ItemType），
 * 金币单独存储。
 */
#ifndef INVENTORY_INVENTORY_H
#define INVENTORY_INVENTORY_H

#include <stdbool.h>
#include "core/types.h"

void  inventory_init(Inventory *inv);

/* 优先叠入同类格，无同类则填入第一个空格；满了返回 false */
bool  inventory_add_item(Inventory *inv, ItemType type, int count);
/* 跨格扣减；总量不足返回 false（不扣除）*/
bool  inventory_remove_item(Inventory *inv, ItemType type, int count);
/* 跨格统计 */
int   inventory_count_item(const Inventory *inv, ItemType type);

Item *inventory_get_active(Inventory *inv);
void  inventory_set_active(Inventory *inv, int slot);

void  inventory_add_coins(Inventory *inv, int amount);
bool  inventory_spend_coins(Inventory *inv, int amount);

#endif /* INVENTORY_INVENTORY_H */
