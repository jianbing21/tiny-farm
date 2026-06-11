/*
 * tests/test_logic.c - 逻辑层单元测试（make test）
 * 不开窗口、不加载纹理，直接验证 gametime/farm/inventory/item/shop。
 */
#include <stdio.h>

#include "core/types.h"
#include "farm/crop.h"
#include "farm/farm.h"
#include "fishing/fishing.h"
#include "gametime/gametime.h"
#include "inventory/inventory.h"
#include "item/item.h"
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

    t.day = DAYS_PER_SEASON + 1;
    CHECK(gametime_get_season(&t) == SEASON_SUMMER);
    CHECK(gametime_get_day_of_season(&t) == 1);
}

static void test_farm_cycle(void)
{
    TileMap   map;
    FarmField field;
    Inventory inv;
    Vector2   target = tile_center(5, 5);
    FarmTile *tile;

    printf("[farm cycle: carrot]\n");
    map_init(&map);
    farm_init(&field);
    inventory_init(&inv);   /* slot 0 = ITEM_SEED_CARROT x5, active=0 */
    tile = &field.tiles[5][5];

    farm_interact(&field, &map, &inv, target); /* 锄地 */
    CHECK(tile->soil == SOIL_PLOWED && !tile->has_crop);

    farm_interact(&field, &map, &inv, target); /* 播种（活跃槽=胡萝卜种子）*/
    CHECK(tile->has_crop && tile->stage == 0);
    CHECK(inventory_count_item(&inv, ITEM_SEED_CARROT) == PLAYER_START_CARROT_SEEDS - 1);

    farm_interact(&field, &map, &inv, target); /* 浇水 */
    CHECK(tile->soil == SOIL_WATERED);

    farm_on_day_passed(&field, 1); /* 胡萝卜每阶段 1 天 */
    CHECK(tile->stage == 1 && tile->soil == SOIL_PLOWED);

    farm_on_day_passed(&field, 1); /* 干燥时不生长 */
    CHECK(tile->stage == 1);

    farm_interact(&field, &map, &inv, target); /* 再浇水 */
    farm_on_day_passed(&field, 1);
    farm_interact(&field, &map, &inv, target); /* 再浇水 */
    farm_on_day_passed(&field, 1);
    CHECK(tile->stage == CROP_STAGES - 1); /* 成熟 */

    farm_interact(&field, &map, &inv, target); /* 收获 */
    CHECK(!tile->has_crop && tile->soil == SOIL_PLOWED);
    CHECK(inventory_count_item(&inv, ITEM_CROP_CARROT) == 1);

    printf("[farm cycle: corn multi-day]\n");
    {
        /* 用独立背包，避免依赖前面状态 */
        Inventory inv2;
        inventory_init(&inv2);
        inventory_add_item(&inv2, ITEM_SEED_CORN, 1); /* goes to slot 1 */
        inventory_set_active(&inv2, 1);

        /* tile at (5,5) is still SOIL_PLOWED after carrot harvest */
        farm_interact(&field, &map, &inv2, target); /* 播种玉米 */
        CHECK(tile->has_crop && (CropType)tile->crop_type == CROP_CORN);
        farm_interact(&field, &map, &inv2, target); /* 浇水 */
        farm_on_day_passed(&field, 2); /* 玉米每阶段 3 天：2 天不够 */
        CHECK(tile->stage == 0 && tile->growth == 2);
        farm_on_day_passed(&field, 1);
        CHECK(tile->stage == 1 && tile->soil == SOIL_PLOWED);
    }

    printf("[farm: dry soil reverts after %d days]\n", SOIL_DRY_REVERT_DAYS);
    {
        FarmField f2;
        TileMap   m2;
        farm_init(&f2); map_init(&m2);
        Inventory inv2; inventory_init(&inv2);
        Vector2 tp = tile_center(8, 8);
        FarmTile *t2 = &f2.tiles[8][8];

        farm_interact(&f2, &m2, &inv2, tp); /* 锄地 */
        CHECK(t2->soil == SOIL_PLOWED);
        farm_on_day_passed(&f2, SOIL_DRY_REVERT_DAYS - 1);
        CHECK(t2->soil == SOIL_PLOWED);     /* 还没到限 */
        farm_on_day_passed(&f2, 1);
        CHECK(t2->soil == SOIL_NONE);       /* 恢复未开垦 */

        /* 收割后也应重置计数 */
        farm_interact(&f2, &m2, &inv2, tp); /* 再锄地 */
        CHECK(t2->growth == 0);
    }

    printf("[farm: water tile not plowable]\n");
    Vector2 water_target = tile_center(30, 22); /* 测试地图水域 */
    farm_interact(&field, &map, &inv, water_target);
    CHECK(field.tiles[22][30].soil == SOIL_NONE);

    printf("[farm: plant requires seed in active slot]\n");
    {
        FarmField field2;
        Inventory inv2;
        TileMap   map2;
        farm_init(&field2);
        map_init(&map2);
        inventory_init(&inv2); /* slot 0 = ITEM_SEED_CARROT x5, active=0 */

        Vector2 t2 = tile_center(6, 5);
        farm_interact(&field2, &map2, &inv2, t2); /* 锄地 */
        CHECK(field2.tiles[5][6].soil == SOIL_PLOWED);

        /* 耗尽活跃槽的胡萝卜种子 */
        inventory_remove_item(&inv2, ITEM_SEED_CARROT,
                              inventory_count_item(&inv2, ITEM_SEED_CARROT));
        farm_interact(&field2, &map2, &inv2, t2); /* 活跃槽空，播种失败 */
        CHECK(!field2.tiles[5][6].has_crop);

        /* 添加番茄种子，选为活跃槽 */
        inventory_add_item(&inv2, ITEM_SEED_TOMATO, 1); /* 进入 slot 0（刚清空）*/
        inventory_set_active(&inv2, 0);
        farm_interact(&field2, &map2, &inv2, t2); /* 播种成功 */
        CHECK(field2.tiles[5][6].has_crop);
        CHECK(inventory_count_item(&inv2, ITEM_SEED_TOMATO) == 0);
    }
}

static void test_item_mapping(void)
{
    printf("[item: type mapping]\n");
    CHECK(item_is_seed(ITEM_SEED_CARROT));
    CHECK(item_is_seed(ITEM_SEED_CORN));
    CHECK(!item_is_seed(ITEM_CROP_CARROT));
    CHECK(item_is_crop(ITEM_CROP_TOMATO));
    CHECK(!item_is_crop(ITEM_FISH_CARP));
    CHECK(item_is_fish(ITEM_FISH_BASS));
    CHECK(!item_is_fish(ITEM_NONE));

    CHECK(item_seed_to_crop(ITEM_SEED_CARROT) == CROP_CARROT);
    CHECK(item_seed_to_crop(ITEM_SEED_CORN)   == CROP_CORN);
    CHECK(item_crop_to_croptype(ITEM_CROP_TOMATO) == CROP_TOMATO);
    CHECK(item_to_fishtype(ITEM_FISH_BASS)    == FISH_BASS);

    CHECK(item_from_seed(CROP_CARROT) == ITEM_SEED_CARROT);
    CHECK(item_from_crop(CROP_CORN)   == ITEM_CROP_CORN);
    CHECK(item_from_fish(FISH_BOOT)   == ITEM_FISH_BOOT);

    printf("[item: sell price]\n");
    CHECK(item_sell_price(ITEM_NONE)         == 0);
    CHECK(item_sell_price(ITEM_SEED_CARROT)  == 0); /* 种子不可售 */
    CHECK(item_sell_price(ITEM_CROP_CARROT)  == crop_get_def(CROP_CARROT)->sell_price);
    CHECK(item_sell_price(ITEM_FISH_BOOT)    == 0); /* 破靴子不可售 */
    CHECK(item_sell_price(ITEM_FISH_CRUCIAN) > 0);
}

static void test_inventory(void)
{
    Inventory inv;

    printf("[inventory: init]\n");
    inventory_init(&inv);
    CHECK(inv.coins == PLAYER_START_COINS);
    CHECK(inv.active_slot == 0);
    CHECK(inventory_count_item(&inv, ITEM_SEED_CARROT) == PLAYER_START_CARROT_SEEDS);

    printf("[inventory: add/remove stacking]\n");
    inventory_add_item(&inv, ITEM_CROP_TOMATO, 3);
    CHECK(inventory_count_item(&inv, ITEM_CROP_TOMATO) == 3);
    /* 相同类型再加，应叠入同格 */
    inventory_add_item(&inv, ITEM_CROP_TOMATO, 2);
    CHECK(inventory_count_item(&inv, ITEM_CROP_TOMATO) == 5);

    CHECK(inventory_remove_item(&inv, ITEM_CROP_TOMATO, 4));
    CHECK(inventory_count_item(&inv, ITEM_CROP_TOMATO) == 1);
    CHECK(!inventory_remove_item(&inv, ITEM_CROP_TOMATO, 2)); /* 只剩 1 */
    CHECK(inventory_count_item(&inv, ITEM_CROP_TOMATO) == 1); /* 未变 */

    printf("[inventory: coins]\n");
    CHECK(!inventory_spend_coins(&inv, PLAYER_START_COINS + 1));
    CHECK(inventory_spend_coins(&inv, 20));
    inventory_add_coins(&inv, 5);
    CHECK(inv.coins == PLAYER_START_COINS - 20 + 5);

    printf("[inventory: active slot]\n");
    inventory_set_active(&inv, 3);
    CHECK(inv.active_slot == 3);
    CHECK(inventory_get_active(&inv) == &inv.slots[3]);

    printf("[inventory: price table sanity]\n");
    for (int i = 0; i < CROP_TYPE_COUNT; ++i) {
        const CropDef *def = crop_get_def((CropType)i);
        CHECK(def->sell_price > 0 && def->seed_price > 0);
        CHECK(def->sell_price > def->seed_price);
        CHECK(def->stage_days > 0);
    }
}

static void test_shop(void)
{
    Inventory inv;

    printf("[shop: sell_all]\n");
    inventory_init(&inv);
    inventory_add_item(&inv, ITEM_CROP_CARROT, 2);
    inventory_add_item(&inv, ITEM_CROP_CORN,   1);
    int baseline = inv.coins;
    int expected = 2 * item_sell_price(ITEM_CROP_CARROT)
                 + 1 * item_sell_price(ITEM_CROP_CORN);
    int gained = shop_sell_all(&inv);
    CHECK(gained == expected);
    CHECK(inv.coins == baseline + gained);
    CHECK(inventory_count_item(&inv, ITEM_CROP_CARROT) == 0);
    CHECK(inventory_count_item(&inv, ITEM_CROP_CORN)   == 0);
    /* 种子不可售，应保留 */
    CHECK(inventory_count_item(&inv, ITEM_SEED_CARROT) == PLAYER_START_CARROT_SEEDS);
    CHECK(shop_sell_all(&inv) == 0); /* 空货架二次卖 */

    printf("[shop: is_bin_at]\n");
    CHECK(shop_is_bin_at(tile_center(SHIPPING_BIN_COL, SHIPPING_BIN_ROW)));
    CHECK(!shop_is_bin_at(tile_center(0, 0)));

    printf("[shop: buy_item]\n");
    int coins_before = inv.coins;
    CHECK(shop_buy_item(&inv, 0) == true);  /* Carrot Seed 5g */
    CHECK(inventory_count_item(&inv, ITEM_SEED_CARROT) == PLAYER_START_CARROT_SEEDS + 1);
    CHECK(inv.coins == coins_before - 5);

    inv.coins = 0;
    CHECK(shop_buy_item(&inv, 2) == false); /* Corn Seed 20g，金币不足 */
    CHECK(inv.coins == 0);
}

static void test_fishing(void)
{
    Inventory inv;

    printf("[fishing: inventory]\n");
    inventory_init(&inv);

    inventory_add_item(&inv, ITEM_FISH_CRUCIAN, 3);
    CHECK(inventory_count_item(&inv, ITEM_FISH_CRUCIAN) == 3);
    CHECK(inventory_remove_item(&inv, ITEM_FISH_CRUCIAN, 2));
    CHECK(!inventory_remove_item(&inv, ITEM_FISH_CRUCIAN, 2)); /* 只剩 1 条 */
    CHECK(inventory_count_item(&inv, ITEM_FISH_CRUCIAN) == 1);

    printf("[fishing: fish def table]\n");
    for (int i = 0; i < FISH_TYPE_COUNT; ++i) {
        const FishDef *def = fish_get_def((FishType)i);
        CHECK(def->name != NULL);
        CHECK(def->sell_price >= 0);   /* 破靴子售价为 0，合法 */
        CHECK(def->weight > 0);
    }

    printf("[fishing: sell through shipping bin]\n");
    inventory_add_item(&inv, ITEM_FISH_CARP, 2);
    int baseline = inv.coins;
    int expected = 1 * item_sell_price(ITEM_FISH_CRUCIAN)
                 + 2 * item_sell_price(ITEM_FISH_CARP);
    int gained   = shop_sell_all(&inv);
    CHECK(gained   == expected);
    CHECK(inv.coins == baseline + gained);
    CHECK(inventory_count_item(&inv, ITEM_FISH_CRUCIAN) == 0);
    CHECK(inventory_count_item(&inv, ITEM_FISH_CARP)    == 0);
    CHECK(shop_sell_all(&inv) == 0);
}

int main(void)
{
    test_gametime();
    test_farm_cycle();
    test_item_mapping();
    test_inventory();
    test_shop();
    test_fishing();

    printf(s_failed ? "\nRESULT: FAILED\n" : "\nRESULT: ALL PASSED\n");
    return s_failed;
}
