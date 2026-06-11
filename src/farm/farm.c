#include "farm/farm.h"

#include "asset/asset.h"
#include "farm/crop.h"
#include "inventory/inventory.h"
#include "item/item.h"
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

/* 单格过一天。
 * growth 字段两用：有作物=当前阶段已累计天数，无作物=干旱天数。
 * 无作物的锄地在 SOIL_DRY_REVERT_DAYS 天后恢复未开垦。
 */
static void tile_pass_day(FarmTile *tile)
{
    if (tile->has_crop) {
        if (tile->soil != SOIL_WATERED || tile->stage >= CROP_STAGES - 1) return;
        tile->growth += 1;
        if (tile->growth >= crop_get_def((CropType)tile->crop_type)->stage_days) {
            tile->stage += 1;
            tile->growth = 0;
            tile->soil   = SOIL_PLOWED;
        }
        return;
    }
    if (tile->soil == SOIL_PLOWED) {
        tile->growth += 1;
        if (tile->growth >= SOIL_DRY_REVERT_DAYS) {
            tile->soil   = SOIL_NONE;
            tile->growth = 0;
        }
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

static void try_plow(FarmTile *tile)
{
    tile->soil   = SOIL_PLOWED;
    tile->growth = 0; /* 重置干旱计数 */
}

static void try_plant(FarmTile *tile, Inventory *inv)
{
    const Item *active = inventory_get_active(inv);
    if (!item_is_seed(active->type)) return;

    CropType crop = item_seed_to_crop(active->type);
    if (!inventory_remove_item(inv, active->type, 1)) return;

    tile->has_crop  = 1;
    tile->crop_type = (unsigned char)crop;
    tile->stage     = 0;
    tile->growth    = 0;
}

static void try_water(FarmTile *tile)
{
    tile->soil = SOIL_WATERED;
}

static void try_harvest(FarmTile *tile, Inventory *inv)
{
    inventory_add_item(inv, item_from_crop((CropType)tile->crop_type), 1);
    tile->has_crop = 0;
    tile->soil     = SOIL_PLOWED;
    tile->growth   = 0; /* 收割后重置干旱计数 */
}

void farm_interact(FarmField *field, const TileMap *map, Inventory *inv,
                   Vector2 target_world)
{
    int c = (int)(target_world.x / TILE_SIZE);
    int r = (int)(target_world.y / TILE_SIZE);

    if (c < 0 || c >= MAP_COLS || r < 0 || r >= MAP_ROWS) return;

    FarmTile *tile = &field->tiles[r][c];

    if (tile->soil == SOIL_NONE) {
        if (map_is_walkable(map, target_world)) {
            try_plow(tile);
        }
    } else if (!tile->has_crop) {
        try_plant(tile, inv);
    } else if (tile->stage >= CROP_STAGES - 1) {
        try_harvest(tile, inv);
    } else if (tile->soil == SOIL_PLOWED) {
        try_water(tile);
    }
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
