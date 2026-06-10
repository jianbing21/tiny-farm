/*
 * core/types.h - 统一数据结构定义
 * 所有跨模块共享的数据结构必须在此定义，模块私有结构留在各自 .c 内。
 */
#ifndef CORE_TYPES_H
#define CORE_TYPES_H

#include <stdbool.h>
#include "raylib.h"
#include "core/config.h"

/* ---- 瓦片 ---- */
typedef enum TileType {
    TILE_GRASS = 0,
    TILE_DIRT,
    TILE_WATER,
    TILE_COUNT
} TileType;

typedef struct TileMap {
    int cols;
    int rows;
    unsigned char tiles[MAP_ROWS][MAP_COLS]; /* 存 TileType */
} TileMap;

/* ---- 朝向 ---- */
typedef enum Direction {
    DIR_DOWN = 0,
    DIR_UP,
    DIR_LEFT,
    DIR_RIGHT,
    DIR_COUNT
} Direction;

/* ---- 精灵帧动画（由 render/sprite 模块操作）---- */
typedef struct SpriteAnim {
    Texture2D texture;
    int   frame_w;     /* 单帧宽 */
    int   frame_h;     /* 单帧高 */
    int   row;         /* 当前播放的图集行 */
    int   first_frame; /* 当前动画段的起始列 */
    int   frame_count; /* 当前动画段的帧数 */
    int   frame;       /* 段内相对帧索引 */
    float fps;
    float timer;
} SpriteAnim;

/* ---- 玩家 ---- */
typedef struct Player {
    Vector2    pos;    /* 世界坐标（像素），锚点为脚底中心 */
    Direction  facing;
    bool       moving;
    SpriteAnim anim;
} Player;

#endif /* CORE_TYPES_H */
