#include "core/game.h"

#include "raylib.h"
#include "core/types.h"
#include "asset/asset.h"
#include "input/input.h"
#include "render/renderer.h"
#include "render/camera.h"
#include "map/map.h"
#include "entity/player.h"

/* 全局游戏状态：仅 game 模块可直接访问，其他模块经接口传参 */
typedef struct GameState {
    TileMap map;
    Player  player;
} GameState;

static GameState s_game;

void game_init(void)
{
    renderer_init();
    asset_load_all();
    map_init(&s_game.map);
    player_init(&s_game.player);
}

static void game_update(float dt)
{
    input_update();
    player_update(&s_game.player, &s_game.map, dt);
    camera_follow(s_game.player.pos, dt);
}

static void game_draw(void)
{
    renderer_begin_frame();

    renderer_begin_world();
    map_draw(&s_game.map);
    player_draw(&s_game.player);
    renderer_end_world();

    DrawFPS(10, 10); /* 调试信息，UI 模块建立后迁入 */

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
