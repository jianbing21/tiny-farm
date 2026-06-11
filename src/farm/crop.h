/*
 * farm/crop.h - 作物定义
 * 维护作物属性表（生长时长、图集坐标）与作物绘制。
 * 新增作物步骤：types.h 的 CropType 加枚举 -> crop.c 的 s_crop_defs 加条目。
 */
#ifndef FARM_CROP_H
#define FARM_CROP_H

#include "core/types.h"

/* 作物属性（只读定义表条目） */
typedef struct CropDef {
    const char *name;          /* 英文名（默认字体不支持中文） */
    float       stage_seconds; /* 每个生长阶段所需时间（秒）；模块 C 改为按天后删除 */
    int         stage_days;    /* 每个生长阶段所需天数（模块 C 启用） */
    int         sell_price;    /* 单个收获物售价（模块 D 启用） */
    int         seed_price;    /* 一份种子买价（模块 D 启用） */
} CropDef;

const CropDef *crop_get_def(CropType type);

/* 在指定瓦片格绘制作物的当前生长阶段（底部对齐瓦片底边） */
void crop_draw(CropType type, int stage, int tile_col, int tile_row);

#endif /* FARM_CROP_H */
