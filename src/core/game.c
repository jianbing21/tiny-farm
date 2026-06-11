#include "core/game.h"

#include <stdio.h>

#include "raylib.h"
#include "core/types.h"
#include "asset/asset.h"
#include "input/input.h"
#include "render/renderer.h"
#include "render/camera.h"
#include "map/map.h"
#include "entity/player.h"
#include "farm/farm.h"
#include "farm/crop.h"
#include "fishing/fishing.h"
#include "gametime/gametime.h"
#include "title/title.h"
#include "save/save.h"
#include "inventory/inventory.h"
#include "shop/shop.h"
#include "ui/ui.h"

/* 全局游戏状态：仅 game 模块可直接访问，其他模块经接口传参 */
typedef struct GameState {
    TileMap         map;
    FarmField       farm;
    Player          player;
    GameTime        time;
    Inventory       inventory;
    CropType        current_seed;
    FishingContext  fishing;
    bool            in_title;
} GameState;

static GameState s_game;

/* 将当前游戏状态写入存档 */
static void do_save(void)
{
    SaveData d;
    d.version       = SAVE_VERSION;
    d.time          = s_game.time;
    d.inventory     = s_game.inventory;
    d.current_seed  = s_game.current_seed;
    d.farm          = s_game.farm;
    d.player_pos    = s_game.player.pos;
    d.player_facing = s_game.player.facing;
    save_write(&d);
}

/* 从 SaveData 还原游戏状态（地图重新生成，钓鱼重置） */
static void apply_save(const SaveData *d)
{
    s_game.time         = d->time;
    s_game.inventory    = d->inventory;
    s_game.current_seed = d->current_seed;
    s_game.farm         = d->farm;
    s_game.player.pos   = d->player_pos;
    s_game.player.facing = d->player_facing;
}

void game_init(void)
{
    renderer_init();
    asset_load_all();
    ui_init();
    map_init(&s_game.map);
    farm_init(&s_game.farm);
    player_init(&s_game.player);
    gametime_init(&s_game.time);
    inventory_init(&s_game.inventory);
    fishing_init(&s_game.fishing);
    s_game.current_seed = CROP_CARROT;
    s_game.in_title     = true;

    title_init(save_exists());
}

/* 出售与购买的结果经 ui_show_message 反馈给玩家 */
static void handle_sell(void)
{
    int  gained = shop_sell_all(&s_game.inventory);
    char text[48];

    if (gained > 0) {
        snprintf(text, sizeof(text), "Sold all! +%d coins", gained);
    } else {
        snprintf(text, sizeof(text), "Nothing to sell");
    }
    ui_show_message(text);
}

static void handle_buy_seed(void)
{
    const CropDef *def = crop_get_def(s_game.current_seed);
    char text[48];

    if (shop_buy_seed(&s_game.inventory, s_game.current_seed)) {
        snprintf(text, sizeof(text), "Bought %s seed (-%d coins)",
                 def->name, def->seed_price);
    } else {
        snprintf(text, sizeof(text), "Not enough coins (%s seed: %d)",
                 def->name, def->seed_price);
    }
    ui_show_message(text);
}

static void game_update(float dt)
{
    if (s_game.in_title) {
        TitleChoice choice = title_update(dt);
        if (choice == TITLE_CONTINUE) {
            SaveData d;
            if (save_read(&d)) {
                apply_save(&d);
            }
            s_game.in_title = false;
        } else if (choice == TITLE_NEW_GAME) {
            s_game.in_title = false;
        }
        return;
    }

    input_update();
    player_update(&s_game.player, &s_game.map, dt);
    camera_follow(s_game.player.pos, dt);

    int seed = input_get_seed_selection();
    if (seed >= 0 && seed < CROP_TYPE_COUNT) {
        s_game.current_seed = (CropType)seed;
    }
    bool action = input_action_pressed();

    if (fishing_is_active(&s_game.fishing)) {
        const char *msg = fishing_update(&s_game.fishing, action,
                                         dt, &s_game.inventory);
        if (msg) {
            ui_show_message(msg);
        }
    } else if (action) {
        Vector2 target = player_get_target_point(&s_game.player);
        int tc = (int)(target.x / TILE_SIZE);
        int tr = (int)(target.y / TILE_SIZE);

        if (map_get_tile(&s_game.map, tc, tr) == TILE_WATER) {
            fishing_try_start(&s_game.fishing);
            ui_show_message("Fishing...");
        } else if (shop_is_bin_at(target)) {
            handle_sell();
        } else {
            farm_interact(&s_game.farm, &s_game.map, &s_game.inventory,
                          target, s_game.current_seed);
        }
    }
    if (input_buy_pressed()) {
        handle_buy_seed();
    }

    int days = gametime_update(&s_game.time, dt);
    if (input_sleep_pressed()) {
        gametime_skip_to_next_day(&s_game.time);
        days += 1;
        do_save();
        ui_show_message("Saved.");
    }
    if (days > 0) {
        farm_on_day_passed(&s_game.farm, days);
    }
    ui_update(dt);
}

static void draw_target_highlight(void)
{
    Vector2 target = player_get_target_point(&s_game.player);
    int     c      = (int)(target.x / TILE_SIZE);
    int     r      = (int)(target.y / TILE_SIZE);

    DrawRectangleLines(c * TILE_SIZE, r * TILE_SIZE, TILE_SIZE, TILE_SIZE,
                       Fade(RAYWHITE, 0.6f));
}

static void game_draw(void)
{
    renderer_begin_frame();

    if (s_game.in_title) {
        title_draw();
        renderer_end_frame();
        return;
    }

    renderer_begin_world();
    map_draw(&s_game.map);
    farm_draw(&s_game.farm);
    shop_draw_bin();
    draw_target_highlight();
    player_draw(&s_game.player);
    renderer_end_world();

    fishing_draw(&s_game.fishing);
    ui_draw(&s_game.time, &s_game.inventory, s_game.current_seed);

    renderer_end_frame();
}

void game_run(void)
{
    while (!input_should_quit()) {
        game_update(GetFrameTime());
        game_draw();
    }
}

void game_shutdown(void)
{
    ui_shutdown();
    asset_unload_all();
    renderer_shutdown();
}
