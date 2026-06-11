#include "map/map.h"
#include "asset/asset.h"

/*
 * LPC 地形图集为 3x6 网格（96x192）：
 * 上部 3x2 为孤岛小块，中部 3x3 为大块地形（中心格为纯色填充瓦片）。
 * 此处统一取中心格 (col=1, row=3) 作为平铺瓦片。
 * 接入 autotile 边缘过渡后此表将扩展为 47 格映射。
 */
#define LPC_FILL_COL 1
#define LPC_FILL_ROW 3

/* TileType -> 图集纹理的映射表，新增地形时同步更新 */
static const AssetId s_tile_asset[TILE_COUNT] = {
    [TILE_GRASS] = ASSET_ID_TILE_GRASS,
    [TILE_DIRT]  = ASSET_ID_TILE_DIRT,
    [TILE_WATER] = ASSET_ID_TILE_WATER,
};

static void fill_rect(TileMap *map, int r0, int c0, int r1, int c1, TileType type)
{
    for (int r = r0; r < r1; ++r) {
        for (int c = c0; c < c1; ++c) {
            map->tiles[r][c] = (unsigned char)type;
        }
    }
}

void map_init(TileMap *map)
{
    map->cols = MAP_COLS;
    map->rows = MAP_ROWS;

    fill_rect(map, 0, 0, map->rows, map->cols, TILE_GRASS);

    /* 临时测试地形：一块耕地 + 一汪池塘（后续由地图数据文件驱动） */
    fill_rect(map, 10, 12, 16, 22, TILE_DIRT);
    fill_rect(map, 20, 28, 25, 36, TILE_WATER);
}

void map_draw(const TileMap *map)
{
    const Rectangle src = {
        LPC_FILL_COL * TILE_SIZE, LPC_FILL_ROW * TILE_SIZE,
        TILE_SIZE, TILE_SIZE,
    };

    for (int r = 0; r < map->rows; ++r) {
        for (int c = 0; c < map->cols; ++c) {
            TileType type = (TileType)map->tiles[r][c];
            Texture2D tex = asset_get_texture(s_tile_asset[type]);
            Vector2   pos = { (float)(c * TILE_SIZE), (float)(r * TILE_SIZE) };
            DrawTextureRec(tex, src, pos, WHITE);
        }
    }
}

TileType map_get_tile(const TileMap *map, int col, int row)
{
    if (col < 0 || col >= map->cols || row < 0 || row >= map->rows) {
        return TILE_GRASS;
    }
    return (TileType)map->tiles[row][col];
}

bool map_is_walkable(const TileMap *map, Vector2 world_pos)
{
    int c = (int)(world_pos.x / TILE_SIZE);
    int r = (int)(world_pos.y / TILE_SIZE);

    if (c < 0 || c >= map->cols || r < 0 || r >= map->rows) {
        return false; /* 地图边界外不可通行 */
    }
    return map->tiles[r][c] != TILE_WATER;
}
