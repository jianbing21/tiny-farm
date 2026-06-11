#include "asset/asset.h"
#include "asset/asset_paths.h"

/* AssetId -> 文件路径映射表，新增资源时同步更新此表与 AssetId 枚举 */
static const char *const s_texture_paths[ASSET_ID_COUNT] = {
    [ASSET_ID_TILE_GRASS]  = ASSET_TILE_GRASS,
    [ASSET_ID_TILE_DIRT]   = ASSET_TILE_DIRT,
    [ASSET_ID_TILE_WATER]  = ASSET_TILE_WATER,
    [ASSET_ID_TILE_PLOWED] = ASSET_TILE_PLOWED,
    [ASSET_ID_TILE_CHEST]  = ASSET_TILE_CHEST,
    [ASSET_ID_PLAYER_WALK] = ASSET_PLAYER_WALK,
    [ASSET_ID_CROPS]       = ASSET_CROPS,
};

static Texture2D s_textures[ASSET_ID_COUNT];

void asset_load_all(void)
{
    for (int i = 0; i < ASSET_ID_COUNT; ++i) {
        s_textures[i] = LoadTexture(s_texture_paths[i]);
        if (s_textures[i].id == 0) {
            TraceLog(LOG_ERROR, "ASSET: failed to load %s", s_texture_paths[i]);
        }
    }
}

void asset_unload_all(void)
{
    for (int i = 0; i < ASSET_ID_COUNT; ++i) {
        UnloadTexture(s_textures[i]);
    }
}

Texture2D asset_get_texture(AssetId id)
{
    return s_textures[id];
}
