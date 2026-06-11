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
    TILE_BUILDING, /* 商店建筑地基，不可行走，视觉由 shop_draw_building 叠绘 */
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

/* ---- 农田 ---- */
typedef enum SoilState {
    SOIL_NONE = 0,   /* 未开垦 */
    SOIL_PLOWED,     /* 已锄地（干） */
    SOIL_WATERED     /* 已浇水（湿润，作物生长中） */
} SoilState;

typedef enum CropType {
    CROP_CARROT = 0,
    CROP_TOMATO,
    CROP_CORN,
    CROP_WHEAT,
    CROP_PEA,
    CROP_PEPPER,
    CROP_WATERMELON,
    CROP_GRAPE,
    CROP_COFFEE,
    CROP_STARFLOWER,
    CROP_GOLDEN_WHEAT,
    CROP_CACTUS,
    CROP_TYPE_COUNT
} CropType;

#define CROP_STAGES 4 /* 生长阶段数：3 个生长期 + 第 4 阶段成熟 */

typedef struct FarmTile {
    unsigned char soil;      /* SoilState */
    unsigned char has_crop;  /* 0/1 */
    unsigned char crop_type; /* CropType */
    unsigned char stage;     /* 0..CROP_STAGES-1，最后一阶段为成熟 */
    unsigned char growth;    /* 当前阶段已累计的生长天数 */
} FarmTile;

typedef struct FarmField {
    FarmTile tiles[MAP_ROWS][MAP_COLS];
} FarmField;

/* ---- 游戏时间（模块 C，由 gametime 模块操作）---- */
typedef enum Season {
    SEASON_SPRING = 0,
    SEASON_SUMMER,
    SEASON_AUTUMN,
    SEASON_WINTER,
    SEASON_COUNT
} Season;

typedef struct GameTime {
    int   day;       /* 总天数，从 1 开始 */
    float day_timer; /* 当天已流逝的实时秒，0..DAY_LENGTH_SECONDS */
} GameTime;

/* ---- 钓鱼（模块 E，由 fishing 模块操作）---- */
typedef enum FishType {
    FISH_CRUCIAN = 0, /* 鲫鱼（普通）  */
    FISH_CARP,        /* 鲤鱼（中等）  */
    FISH_BASS,        /* 鲈鱼（稀有）  */
    FISH_BOOT,        /* 破靴子（趣味）*/
    FISH_TYPE_COUNT
} FishType;

/* ---- 物品类型（统一种子/作物/鱼，物品栏重构）----
 * 关键不变量：ITEM_SEED_CARROT + CropType = 对应种子
 *             ITEM_CROP_CARROT + CropType = 对应作物
 *             ITEM_FISH_CRUCIAN + FishType = 对应鱼
 * 新增作物须在 ITEM_SEED/CROP 两块各追加，且顺序与 CropType 一致。
 */
typedef enum ItemType {
    ITEM_NONE = 0,
    /* 种子（顺序必须与 CropType 严格对齐）*/
    ITEM_SEED_CARROT, ITEM_SEED_TOMATO, ITEM_SEED_CORN,
    ITEM_SEED_WHEAT, ITEM_SEED_PEA, ITEM_SEED_PEPPER,
    ITEM_SEED_WATERMELON, ITEM_SEED_GRAPE, ITEM_SEED_COFFEE,
    ITEM_SEED_STARFLOWER, ITEM_SEED_GOLDEN_WHEAT, ITEM_SEED_CACTUS,
    /* 作物（顺序必须与 CropType 严格对齐）*/
    ITEM_CROP_CARROT, ITEM_CROP_TOMATO, ITEM_CROP_CORN,
    ITEM_CROP_WHEAT, ITEM_CROP_PEA, ITEM_CROP_PEPPER,
    ITEM_CROP_WATERMELON, ITEM_CROP_GRAPE, ITEM_CROP_COFFEE,
    ITEM_CROP_STARFLOWER, ITEM_CROP_GOLDEN_WHEAT, ITEM_CROP_CACTUS,
    /* 鱼（ITEM_FISH_CRUCIAN + FishType = 对应鱼）*/
    ITEM_FISH_CRUCIAN, ITEM_FISH_CARP, ITEM_FISH_BASS, ITEM_FISH_BOOT,
    ITEM_TYPE_COUNT
} ItemType;

typedef struct Item {
    ItemType type;
    int      count;
} Item;

/* ---- 背包（8 格热键栏 + 金币）---- */
typedef struct Inventory {
    Item slots[INV_SLOTS]; /* 玩家自由安排格子内容 */
    int  active_slot;
    int  coins;
} Inventory;

#endif /* CORE_TYPES_H */
