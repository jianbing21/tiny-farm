/*
 * tests/test_logic.c - 逻辑层单元测试（make test）
 * 不开窗口、不加载纹理，直接验证 gametime/farm/inventory 的纯逻辑。
 * 改动这三个模块后必须跑通本测试再提交。
 */
#include <stdio.h>

#include "core/types.h"
#include "farm/crop.h"
#include "farm/farm.h"
#include "fishing/fishing.h"
#include "gametime/gametime.h"
#include "inventory/inventory.h"
#include "map/map.h"
#include "shop/shop.h"

static int s_failed;

#define CHECK(cond)                                  \
    do {                                             \
        if (cond) {                                  \
            printf("  PASS  %s\n", #cond);           \
        } else {                                     \
            printf("  FAIL  %s\n", #cond);           \
            s_failed = 1;                            \
        }                                            \
    } while (0)

/* 瓦片中心的世界坐标，作为 farm_interact 的目标点 */
static Vector2 tile_center(int c, int r)
{
    return (Vector2){ (c + 0.5f) * TILE_SIZE, (r + 0.5f) * TILE_SIZE };
}

static void test_gametime(void)
{
    GameTime t;

    printf("[gametime]\n");
    gametime_init(&t);
    CHECK(t.day == 1);

    CHECK(gametime_update(&t, DAY_LENGTH_SECONDS - 0.1f) == 0);
    CHECK(t.day == 1);
    CHECK(gametime_update(&t, 0.2f) == 1);
    CHECK(t.day == 2);

    gametime_skip_to_next_day(&t);
    CHECK(t.day == 3);
    CHECK(t.day_timer == 0.0f);
    CHECK(gametime_get_season(&t) == SEASON_SPRING);
    CHECK(gametime_get_day_of_season(&t) == 3);

    /* 跨季：第 DAYS_PER_SEASON+1 天进入夏季 */
    t.day = DAYS_PER_SEASON + 1;
    CHECK(gametime_get_season(&t) == SEASON_SUMMER);
    CHECK(gametime_get_day_of_season(&t) == 1);
}

static void test_farm_cycle(void)
{
    TileMap   map;
    FarmField field;
    Inventory inv;
    Vector2   target = tile_center(5, 5); /* 测试地图上 (5,5) 为草地 */
    FarmTile *tile;

    printf("[farm cycle: carrot]\n");
    map_init(&map);
    farm_init(&field);
    inventory_init(&inv);
    tile = &field.tiles[5][5];

    farm_interact(&field, &map, &inv, target, CROP_CARROT); /* 锄地 */
    CHECK(tile->soil == SOIL_PLOWED && !tile->has_crop);

    farm_interact(&field, &map, &inv, target, CROP_CARROT); /* 播种 */
    CHECK(tile->has_crop && tile->stage == 0);

    farm_interact(&field, &map, &inv, target, CROP_CARROT); /* 浇水 */
    CHECK(tile->soil == SOIL_WATERED);

    farm_on_day_passed(&field, 1); /* 胡萝卜每阶段 1 天 */
    CHECK(tile->stage == 1 && tile->soil == SOIL_PLOWED);

    farm_on_day_passed(&field, 1); /* 干燥时不生长 */
    CHECK(tile->stage == 1);

    farm_interact(&field, &map, &inv, target, CROP_CARROT); /* 再浇水 */
    farm_on_day_passed(&field, 1);
    farm_interact(&field, &map, &inv, target, CROP_CARROT);
    farm_on_day_passed(&field, 1);
    CHECK(tile->stage == CROP_STAGES - 1); /* 成熟 */

    farm_interact(&field, &map, &inv, target, CROP_CARROT); /* 收获 */
    CHECK(!tile->has_crop && tile->soil == SOIL_PLOWED);
    CHECK(inventory_get_crop(&inv, CROP_CARROT) == 1);

    printf("[farm cycle: corn multi-day]\n");
    inventory_add_seed(&inv, CROP_CORN, 1);
    farm_interact(&field, &map, &inv, target, CROP_CORN); /* 播种玉米 */
    farm_interact(&field, &map, &inv, target, CROP_CORN); /* 浇水 */
    farm_on_day_passed(&field, 2); /* 玉米每阶段 3 天：2 天不够 */
    CHECK(tile->stage == 0 && tile->growth == 2);
    farm_on_day_passed(&field, 1);
    CHECK(tile->stage == 1 && tile->soil == SOIL_PLOWED);

    printf("[farm: water tile not plowable]\n");
    Vector2 water_target = tile_center(30, 22); /* 测试地图水域 */
    farm_interact(&field, &map, &inv, water_target, CROP_CARROT);
    CHECK(field.tiles[22][30].soil == SOIL_NONE);

    printf("[farm: plant requires seed]\n");
    Vector2 t2 = tile_center(6, 5);
    farm_interact(&field, &map, &inv, t2, CROP_TOMATO); /* 锄地 */
    farm_interact(&field, &map, &inv, t2, CROP_TOMATO); /* 无番茄种子，播种失败 */
    CHECK(!field.tiles[5][6].has_crop);
    inventory_add_seed(&inv, CROP_TOMATO, 1);
    farm_interact(&field, &map, &inv, t2, CROP_TOMATO); /* 有种子，播种成功 */
    CHECK(field.tiles[5][6].has_crop);
    CHECK(inventory_get_seed(&inv, CROP_TOMATO) == 0); /* 播种消耗种子 */
}

static void test_shop(void)
{
    Inventory inv;

    printf("[shop]\n");
    inventory_init(&inv);
    CHECK(inventory_get_seed(&inv, CROP_CARROT) == PLAYER_START_CARROT_SEEDS);

    CHECK(shop_buy_seed(&inv, CROP_CORN) == true);
    CHECK(inventory_get_seed(&inv, CROP_CORN) == 1);
    CHECK(inv.coins ==
          PLAYER_START_COINS - crop_get_def(CROP_CORN)->seed_price);

    inv.coins = 0;
    CHECK(shop_buy_seed(&inv, CROP_CARROT) == false); /* 金币不足拒绝 */

    CHECK(shop_is_bin_at(tile_center(SHIPPING_BIN_COL, SHIPPING_BIN_ROW)));
    CHECK(!shop_is_bin_at(tile_center(0, 0)));

    inventory_add_crop(&inv, CROP_CARROT, 2);
    inventory_add_crop(&inv, CROP_CORN, 1);
    int gained = shop_sell_all(&inv);
    CHECK(gained == 2 * crop_get_def(CROP_CARROT)->sell_price +
                    crop_get_def(CROP_CORN)->sell_price);
    CHECK(inv.coins == gained);
    CHECK(inventory_get_crop(&inv, CROP_CARROT) == 0);
    CHECK(shop_sell_all(&inv) == 0); /* 空背包卖出得 0 */
}

static void test_inventory(void)
{
    Inventory inv;

    printf("[inventory]\n");
    inventory_init(&inv);
    CHECK(inv.coins == PLAYER_START_COINS);

    inventory_add_crop(&inv, CROP_TOMATO, 3);
    CHECK(inventory_remove_crop(&inv, CROP_TOMATO, 2) == true);
    CHECK(inventory_remove_crop(&inv, CROP_TOMATO, 2) == false);
    CHECK(inventory_get_crop(&inv, CROP_TOMATO) == 1);

    CHECK(inventory_spend_coins(&inv, PLAYER_START_COINS + 1) == false);
    CHECK(inventory_spend_coins(&inv, 20) == true);
    inventory_add_coins(&inv, 5);
    CHECK(inv.coins == PLAYER_START_COINS - 20 + 5);

    /* 价格表完备性：售价、种子价均为正且能回本（3 株收获 > 种子价） */
    for (int i = 0; i < CROP_TYPE_COUNT; ++i) {
        const CropDef *def = crop_get_def((CropType)i);
        CHECK(def->sell_price > 0 && def->seed_price > 0);
        CHECK(def->sell_price > def->seed_price);
        CHECK(def->stage_days > 0);
    }
}

static void test_fishing(void)
{
    Inventory inv;

    printf("[fishing: inventory]\n");
    inventory_init(&inv);

    inventory_add_fish(&inv, FISH_CRUCIAN, 3);
    CHECK(inventory_get_fish(&inv, FISH_CRUCIAN) == 3);
    CHECK(inventory_remove_fish(&inv, FISH_CRUCIAN, 2) == true);
    CHECK(inventory_remove_fish(&inv, FISH_CRUCIAN, 2) == false); /* 只剩 1 条 */
    CHECK(inventory_get_fish(&inv, FISH_CRUCIAN) == 1);

    printf("[fishing: fish def table]\n");
    for (int i = 0; i < FISH_TYPE_COUNT; ++i) {
        const FishDef *def = fish_get_def((FishType)i);
        CHECK(def->name != NULL);
        CHECK(def->sell_price >= 0);   /* 破靴子售价为 0，合法 */
        CHECK(def->weight > 0);
    }

    printf("[fishing: sell through shipping bin]\n");
    inventory_add_fish(&inv, FISH_CARP, 2);
    int baseline = inv.coins;
    int expected = 1 * fish_get_def(FISH_CRUCIAN)->sell_price
                 + 2 * fish_get_def(FISH_CARP)->sell_price;
    int gained   = shop_sell_all(&inv);
    CHECK(gained   == expected);
    CHECK(inv.coins == baseline + gained);
    CHECK(inventory_get_fish(&inv, FISH_CRUCIAN) == 0);
    CHECK(inventory_get_fish(&inv, FISH_CARP)    == 0);
    CHECK(shop_sell_all(&inv) == 0); /* 再卖一次应得 0 */
}

int main(void)
{
    test_gametime();
    test_farm_cycle();
    test_inventory();
    test_shop();
    test_fishing();

    printf(s_failed ? "\nRESULT: FAILED\n" : "\nRESULT: ALL PASSED\n");
    return s_failed;
}
