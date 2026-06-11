/*
 * asset/asset.h - 资源管理器
 * 负责所有纹理/音频的加载、缓存与释放。
 * 业务模块通过 AssetId 获取资源，不直接接触文件路径。
 */
#ifndef ASSET_ASSET_H
#define ASSET_ASSET_H

#include "raylib.h"

typedef enum AssetId {
    ASSET_ID_TILE_GRASS = 0,
    ASSET_ID_TILE_DIRT,
    ASSET_ID_TILE_WATER,
    ASSET_ID_TILE_PLOWED,
    ASSET_ID_TILE_CHEST,
    ASSET_ID_PLAYER_WALK,
    ASSET_ID_CROPS,
    ASSET_ID_COUNT
} AssetId;

void      asset_load_all(void);   /* 必须在窗口创建后调用 */
void      asset_unload_all(void);
Texture2D asset_get_texture(AssetId id);

#endif /* ASSET_ASSET_H */
