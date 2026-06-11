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
#include "entity/pet.h"

typedef struct GameState {
    TileMap        map;
    FarmField      farm;
    Player         player;
    GameTime       time;
    Inventory      inventory;
    FishingContext fishing;
    ShopContext    shop;
    Pet            pet;
    bool           in_title;
    bool           quit_requested;
} GameState;

static GameState s_game;

static void do_save(void)
{
    SaveData d;
    d.version       = SAVE_VERSION;
    d.time          = s_game.time;
    d.inventory     = s_game.inventory;
    d.farm          = s_game.farm;
    d.player_pos    = s_game.player.pos;
    d.player_facing = s_game.player.facing;
    save_write(&d);
}

static void apply_save(const SaveData *d)
{
    s_game.time      = d->time;
    s_game.inventory = d->inventory;
    s_game.farm      = d->farm;
    s_game.player.pos    = d->player_pos;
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
    shop_ctx_init(&s_game.shop);
    pet_init(&s_game.pet, s_game.player.pos);
    s_game.in_title       = true;
    s_game.quit_requested = false;

    title_init(save_exists());
}

static void handle_sell(void)
{
    int  gained = shop_sell_all(&s_game.inventory);
    char text[48];
    if (gained > 0) {
        snprintf(text, sizeof(text), "Sold all! +%dg", gained);
    } else {
        snprintf(text, sizeof(text), "Nothing to sell");
    }
    ui_show_message(text);
}

static void game_update(float dt)
{
    /* ---- 标题画面 ---- */
    if (s_game.in_title) {
        TitleChoice choice = title_update(dt);
        if (choice == TITLE_CONTINUE) {
            SaveData d;
            if (save_read(&d)) apply_save(&d);
            s_game.in_title = false;
        } else if (choice == TITLE_NEW_GAME) {
            s_game.in_title = false;
        }
        return;
    }

    /* ---- ESC 上下文处理 ---- */
    if (IsKeyPressed(KEY_ESCAPE)) {
        if (shop_ctx_is_open(&s_game.shop)) {
            shop_ctx_close(&s_game.shop);
        } else {
            s_game.quit_requested = true;
        }
        return;
    }

    /* ---- 商店 UI 打开时：仅处理商店输入，不走其他逻辑 ---- */
    if (shop_ctx_is_open(&s_game.shop)) {
        const char *msg = shop_ctx_update(&s_game.shop, &s_game.inventory);
        if (msg) ui_show_message(msg);
        ui_update(dt);
        return;
    }

    /* ---- 正常游戏逻辑 ---- */
    input_update();
    player_update(&s_game.player, &s_game.map, dt);
    pet_update(&s_game.pet, s_game.player.pos, dt);
    camera_follow(s_game.player.pos, dt);

    /* 热键栏切槽 */
    int slot = input_get_slot_selection();
    if (slot >= 0) {
        inventory_set_active(&s_game.inventory, slot);
    }

    bool action = input_action_pressed();

    if (fishing_is_active(&s_game.fishing)) {
        const char *msg = fishing_update(&s_game.fishing, action,
                                         dt, &s_game.inventory);
        if (msg) ui_show_message(msg);
    } else if (action) {
        Vector2 target = player_get_target_point(&s_game.player);
        int tc = (int)(target.x / TILE_SIZE);
        int tr = (int)(target.y / TILE_SIZE);

        if (map_get_tile(&s_game.map, tc, tr) == TILE_WATER) {
            fishing_try_start(&s_game.fishing);
            ui_show_message("Fishing...");
        } else if (shop_is_bin_at(target)) {
            handle_sell();
        } else if (pet_is_at(&s_game.pet, target)) {
            ui_show_message(pet_interact());
        } else if (shop_is_building_at(target)) {
            shop_ctx_open(&s_game.shop);
        } else {
            farm_interact(&s_game.farm, &s_game.map,
                          &s_game.inventory, target);
        }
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
    shop_draw_building();
    shop_draw_bin();
    draw_target_highlight();
    pet_draw(&s_game.pet);
    player_draw(&s_game.player);
    renderer_end_world();

    fishing_draw(&s_game.fishing);
    ui_draw(&s_game.time, &s_game.inventory);

    if (shop_ctx_is_open(&s_game.shop)) {
        shop_ctx_draw(&s_game.shop, &s_game.inventory);
    }

    renderer_end_frame();
}

void game_run(void)
{
    while (!input_should_quit() && !s_game.quit_requested) {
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
