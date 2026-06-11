#include "shop/shop.h"

#include "asset/asset.h"
#include "farm/crop.h"
#include "fishing/fishing.h"
#include "inventory/inventory.h"

/* chest.png（LPC base，2x3 格）中关盖箱所在格 */
#define CHEST_CLOSED_COL 0
#define CHEST_CLOSED_ROW 0

bool shop_is_bin_at(Vector2 world)
{
    int c = (int)(world.x / TILE_SIZE);
    int r = (int)(world.y / TILE_SIZE);

    return c == SHIPPING_BIN_COL && r == SHIPPING_BIN_ROW;
}

int shop_sell_all(Inventory *inv)
{
    int gained = 0;

    for (int i = 0; i < CROP_TYPE_COUNT; ++i) {
        int count = inventory_get_crop(inv, (CropType)i);
        if (count > 0 && inventory_remove_crop(inv, (CropType)i, count)) {
            gained += count * crop_get_def((CropType)i)->sell_price;
        }
    }
    for (int i = 0; i < FISH_TYPE_COUNT; ++i) {
        int count = inventory_get_fish(inv, (FishType)i);
        if (count > 0 && inventory_remove_fish(inv, (FishType)i, count)) {
            gained += count * fish_get_def((FishType)i)->sell_price;
        }
    }
    inventory_add_coins(inv, gained);
    return gained;
}

bool shop_buy_seed(Inventory *inv, CropType type)
{
    if (!inventory_spend_coins(inv, crop_get_def(type)->seed_price)) {
        return false;
    }
    inventory_add_seed(inv, type, 1);
    return true;
}

void shop_draw_bin(void)
{
    const Rectangle src = {
        CHEST_CLOSED_COL * TILE_SIZE, CHEST_CLOSED_ROW * TILE_SIZE,
        TILE_SIZE, TILE_SIZE,
    };
    Vector2 pos = {
        (float)(SHIPPING_BIN_COL * TILE_SIZE),
        (float)(SHIPPING_BIN_ROW * TILE_SIZE),
    };

    DrawTextureRec(asset_get_texture(ASSET_ID_TILE_CHEST), src, pos, WHITE);
}
