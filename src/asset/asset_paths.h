/*
 * asset/asset_paths.h - 资源路径统一管理
 * 项目内所有资源文件路径必须在此定义，业务代码禁止硬编码路径字符串。
 * 注意：路径相对于运行目录（项目根），见 Makefile 的 run 目标。
 */
#ifndef ASSET_ASSET_PATHS_H
#define ASSET_ASSET_PATHS_H

#define ASSET_ROOT "assets/"

/* ---- 地形瓦片（LPC base，3x6 autotile 图集）---- */
#define ASSET_TILE_GRASS   ASSET_ROOT "tiles/grass.png"
#define ASSET_TILE_DIRT    ASSET_ROOT "tiles/dirt.png"
#define ASSET_TILE_WATER   ASSET_ROOT "tiles/water.png"
#define ASSET_TILE_PLOWED  ASSET_ROOT "tiles/plowed_soil.png"
#define ASSET_TILE_CHEST   ASSET_ROOT "tiles/chest.png" /* 2x3 格，左上为关盖箱 */

/* ---- 角色精灵 ---- */
#define ASSET_PLAYER_WALK  ASSET_ROOT "sprites/player_walk.png"

/* ---- 作物图集（[LPC] Crops 整图，源矩形坐标见 farm/crop.c）---- */
#define ASSET_CROPS        ASSET_ROOT "sprites/crops.png"

#endif /* ASSET_ASSET_PATHS_H */
