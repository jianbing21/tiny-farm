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

/* 全局游戏状态：仅 game 模块可直接访问，其他模块经接口传参 */
typedef struct GameState {
    TileMap   map;
    FarmField farm;
    Player    player;
    CropType  current_seed;
} GameState;

static GameState s_game;

void game_init(void)
{
    renderer_init();
    asset_load_all();
    map_init(&s_game.map);
    farm_init(&s_game.farm);
    player_init(&s_game.player);
    s_game.current_seed = CROP_CARROT;
}

static void game_update(float dt)
{
    input_update();
    player_update(&s_game.player, &s_game.map, dt);
    camera_follow(s_game.player.pos, dt);

    int seed = input_get_seed_selection();
    if (seed >= 0 && seed < CROP_TYPE_COUNT) {
        s_game.current_seed = (CropType)seed;
    }
    if (input_action_pressed()) {
        farm_interact(&s_game.farm, &s_game.map,
                      player_get_target_point(&s_game.player),
                      s_game.current_seed);
    }
    farm_update(&s_game.farm, dt);
}

static void draw_target_highlight(void)
{
    Vector2 target = player_get_target_point(&s_game.player);
    int     c      = (int)(target.x / TILE_SIZE);
    int     r      = (int)(target.y / TILE_SIZE);

    DrawRectangleLines(c * TILE_SIZE, r * TILE_SIZE, TILE_SIZE, TILE_SIZE,
                       Fade(RAYWHITE, 0.6f));
}

/* 临时 HUD：模块 D（UI 系统）就绪后迁移 */
static void draw_debug_hud(void)
{
    char text[128];

    snprintf(text, sizeof(text), "Seed [1-3]: %s",
             crop_get_def(s_game.current_seed)->name);
    DrawText(text, 10, 34, 20, RAYWHITE);

    snprintf(text, sizeof(text), "Harvest  Carrot:%d  Tomato:%d  Corn:%d",
             farm_get_harvest_count(CROP_CARROT),
             farm_get_harvest_count(CROP_TOMATO),
             farm_get_harvest_count(CROP_CORN));
    DrawText(text, 10, 58, 20, RAYWHITE);

    DrawFPS(10, 10);
}

static void game_draw(void)
{
    renderer_begin_frame();

    renderer_begin_world();
    map_draw(&s_game.map);
    farm_draw(&s_game.farm);
    draw_target_highlight();
    player_draw(&s_game.player);
    renderer_end_world();

    draw_debug_hud();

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
    asset_unload_all();
    renderer_shutdown();
}
