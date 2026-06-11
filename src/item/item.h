/*
 * item/item.h - 物品类型映射与图标绘制
 * 纯数据模块：提供 ItemType 与 CropType/FishType 之间的双向映射，
 * 以及物品名称、售价查询和图标绘制接口。
 * 不依赖输入/渲染相机，可在测试中使用（item_draw_icon 除外）。
 */
#ifndef ITEM_ITEM_H
#define ITEM_ITEM_H

#include "core/types.h"

/* ---- 类型判断 ---- */
bool item_is_seed(ItemType type);
bool item_is_crop(ItemType type);
bool item_is_fish(ItemType type);

/* ---- 双向映射 ---- */
CropType item_seed_to_crop(ItemType seed);   /* ITEM_SEED_* -> CropType */
CropType item_crop_to_croptype(ItemType crop); /* ITEM_CROP_* -> CropType */
FishType item_to_fishtype(ItemType fish);    /* ITEM_FISH_* -> FishType */

ItemType item_from_seed(CropType crop);  /* CropType -> ITEM_SEED_* */
ItemType item_from_crop(CropType crop);  /* CropType -> ITEM_CROP_* */
ItemType item_from_fish(FishType fish);  /* FishType -> ITEM_FISH_* */

/* ---- 属性查询 ---- */
int         item_sell_price(ItemType type); /* 0 表示不可售（种子、破靴子）*/
const char *item_name(ItemType type);

/* ---- 图标绘制（需 raylib，在 renderer_end_world 后调用）---- */
void item_draw_icon(ItemType type, Rectangle dest);

#endif /* ITEM_ITEM_H */
