#include "entity/player.h"

#include "asset/asset.h"
#include "input/input.h"
#include "map/map.h"
#include "render/sprite.h"

/* Direction -> LPC 图集行号的映射表 */
static const int s_facing_row[DIR_COUNT] = {
    [DIR_DOWN]  = LPC_ROW_DOWN,
    [DIR_UP]    = LPC_ROW_UP,
    [DIR_LEFT]  = LPC_ROW_LEFT,
    [DIR_RIGHT] = LPC_ROW_RIGHT,
};

void player_init(Player *player)
{
    player->pos    = (Vector2){ MAP_COLS * TILE_SIZE / 2.0f,
                                MAP_ROWS * TILE_SIZE / 2.0f };
    player->facing = DIR_DOWN;
    player->moving = false;

    sprite_anim_init(&player->anim, asset_get_texture(ASSET_ID_PLAYER_WALK),
                     LPC_FRAME_SIZE, LPC_FRAME_SIZE, LPC_WALK_FPS);
    sprite_anim_play(&player->anim, s_facing_row[player->facing],
                     LPC_IDLE_FRAME, 1);
}

static Direction facing_from_axis(Vector2 axis, Direction fallback)
{
    if (axis.y < 0.0f) return DIR_UP;
    if (axis.y > 0.0f) return DIR_DOWN;
    if (axis.x < 0.0f) return DIR_LEFT;
    if (axis.x > 0.0f) return DIR_RIGHT;
    return fallback;
}

static void move_with_collision(Player *player, const TileMap *map,
                                Vector2 axis, float dt)
{
    /* 分轴位移 + 碰撞检测，保证沿障碍物边缘可滑动 */
    Vector2 next = player->pos;
    next.x += axis.x * PLAYER_MOVE_SPEED * dt;
    if (map_is_walkable(map, next)) {
        player->pos.x = next.x;
    }

    next = player->pos;
    next.y += axis.y * PLAYER_MOVE_SPEED * dt;
    if (map_is_walkable(map, next)) {
        player->pos.y = next.y;
    }
}

void player_update(Player *player, const TileMap *map, float dt)
{
    Vector2 axis = input_get_move_axis();

    player->moving = (axis.x != 0.0f || axis.y != 0.0f);
    if (!player->moving) {
        /* 站立：当前朝向的站立帧 */
        sprite_anim_play(&player->anim, s_facing_row[player->facing],
                         LPC_IDLE_FRAME, 1);
        return;
    }

    player->facing = facing_from_axis(axis, player->facing);
    move_with_collision(player, map, axis, dt);

    sprite_anim_play(&player->anim, s_facing_row[player->facing],
                     LPC_WALK_FIRST, LPC_WALK_FRAMES);
    sprite_anim_update(&player->anim, dt);
}

void player_draw(const Player *player)
{
    sprite_anim_draw(&player->anim, player->pos);
}

Vector2 player_get_target_point(const Player *player)
{
    static const Vector2 s_dir_offset[DIR_COUNT] = {
        [DIR_DOWN]  = {  0.0f,  1.0f },
        [DIR_UP]    = {  0.0f, -1.0f },
        [DIR_LEFT]  = { -1.0f,  0.0f },
        [DIR_RIGHT] = {  1.0f,  0.0f },
    };
    Vector2 off = s_dir_offset[player->facing];

    return (Vector2){ player->pos.x + off.x * TILE_SIZE,
                      player->pos.y + off.y * TILE_SIZE };
}
