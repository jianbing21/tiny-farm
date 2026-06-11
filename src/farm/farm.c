#include "farm/farm.h"

#include "asset/asset.h"
#include "farm/crop.h"
#include "inventory/inventory.h"
#include "map/map.h"

/* 湿润耕地的色调（在干耕地纹理上叠加深色模拟） */
#define WATERED_TINT (Color){ 170, 140, 130, 255 }

/* plowed_soil 图集（LPC 3x6 autotile）中纯耕地的中心格 */
#define PLOWED_FILL_COL 1
#define PLOWED_FILL_ROW 3

void farm_init(FarmField *field)
{
    for (int r = 0; r < MAP_ROWS; ++r) {
        for (int c = 0; c < MAP_COLS; ++c) {
            field->tiles[r][c] = (FarmTile){ 0 };
        }
    }
}

/* 单格过一天：湿润且未成熟才生长；进阶后回干，当天剩余天数不再生长 */
static void tile_pass_day(FarmTile *tile)
{
    if (!tile->has_crop || tile->soil != SOIL_WATERED ||
        tile->stage >= CROP_STAGES - 1) {
        return;
    }
    tile->growth += 1;
    if (tile->growth >= crop_get_def((CropType)tile->crop_type)->stage_days) {
        tile->stage += 1;
        tile->growth = 0;
        tile->soil   = SOIL_PLOWED; /* 进入新阶段，需再次浇水 */
    }
}

void farm_on_day_passed(FarmField *field, int days)
{
    for (int r = 0; r < MAP_ROWS; ++r) {
        for (int c = 0; c < MAP_COLS; ++c) {
            for (int d = 0; d < days; ++d) {
                tile_pass_day(&field->tiles[r][c]);
            }
        }
    }
}

/* 各操作职责单一，便于后续接入音效/动画/工具消耗 */

static void try_plow(FarmTile *tile)
{
    tile->soil = SOIL_PLOWED;
}

static void try_plant(FarmTile *tile, Inventory *inv, CropType seed)
{
    if (!inventory_remove_seed(inv, seed, 1)) {
        return; /* 没有该种子，按 B 购买 */
    }
    tile->has_crop  = 1;
    tile->crop_type = (unsigned char)seed;
    tile->stage     = 0;
    tile->growth    = 0;
}

static void try_water(FarmTile *tile)
{
    tile->soil = SOIL_WATERED;
}

static void try_harvest(FarmTile *tile, Inventory *inv)
{
    inventory_add_crop(inv, (CropType)tile->crop_type, 1);
    tile->has_crop = 0;
    tile->soil     = SOIL_PLOWED; /* 收获后保留耕地，可直接再播种 */
}

void farm_interact(FarmField *field, const TileMap *map, Inventory *inv,
                   Vector2 target_world, CropType seed)
{
    int c = (int)(target_world.x / TILE_SIZE);
    int r = (int)(target_world.y / TILE_SIZE);

    if (c < 0 || c >= MAP_COLS || r < 0 || r >= MAP_ROWS) {
        return;
    }
    FarmTile *tile = &field->tiles[r][c];

    /* 上下文自动判断：按目标格当前状态决定操作 */
    if (tile->soil == SOIL_NONE) {
        if (map_is_walkable(map, target_world)) {
            try_plow(tile); /* 仅可通行地形（非水域）允许开垦 */
        }
    } else if (!tile->has_crop) {
        try_plant(tile, inv, seed);
    } else if (tile->stage >= CROP_STAGES - 1) {
        try_harvest(tile, inv);
    } else if (tile->soil == SOIL_PLOWED) {
        try_water(tile);
    }
    /* 已浇水且未成熟：无操作，等待生长 */
}

static void draw_soil(const FarmTile *tile, int c, int r)
{
    const Rectangle src = {
        PLOWED_FILL_COL * TILE_SIZE, PLOWED_FILL_ROW * TILE_SIZE,
        TILE_SIZE, TILE_SIZE,
    };
    Vector2 pos  = { (float)(c * TILE_SIZE), (float)(r * TILE_SIZE) };
    Color   tint = (tile->soil == SOIL_WATERED) ? WATERED_TINT : WHITE;

    DrawTextureRec(asset_get_texture(ASSET_ID_TILE_PLOWED), src, pos, tint);
}

void farm_draw(const FarmField *field)
{
    /* 先画全部土壤，再画作物，避免相邻高杆作物被土壤覆盖 */
    for (int r = 0; r < MAP_ROWS; ++r) {
        for (int c = 0; c < MAP_COLS; ++c) {
            if (field->tiles[r][c].soil != SOIL_NONE) {
                draw_soil(&field->tiles[r][c], c, r);
            }
        }
    }
    for (int r = 0; r < MAP_ROWS; ++r) {
        for (int c = 0; c < MAP_COLS; ++c) {
            const FarmTile *tile = &field->tiles[r][c];
            if (tile->has_crop) {
                crop_draw((CropType)tile->crop_type, tile->stage, c, r);
            }
        }
    }
}
