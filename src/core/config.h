/*
 * core/config.h - 全局配置常量
 * 所有可调参数统一在此定义，禁止在业务代码中出现魔法数字。
 */
#ifndef CORE_CONFIG_H
#define CORE_CONFIG_H

/* ---- 窗口 ---- */
#define GAME_TITLE    "TinyFarm"
#define SCREEN_WIDTH  1280
#define SCREEN_HEIGHT 720
#define TARGET_FPS    60

/* ---- 像素与瓦片（LPC 素材标准：32x32 瓦片）---- */
#define TILE_SIZE    32   /* 瓦片尺寸（像素） */
#define RENDER_SCALE 2.0f /* 像素画放大倍数 */

/* ---- 地图 ---- */
#define MAP_COLS 40
#define MAP_ROWS 30

/* ---- 玩家 ---- */
#define PLAYER_MOVE_SPEED 140.0f /* 移动速度（世界像素/秒） */

/* ---- 游戏时间（模块 C）---- */
#define DAY_LENGTH_SECONDS 120.0f /* 一个游戏日的实时秒数 */
#define DAYS_PER_SEASON    28     /* 每季天数 */

/* ---- 经济（模块 D）---- */
#define PLAYER_START_COINS        50 /* 开局金币 */
#define PLAYER_START_CARROT_SEEDS 5  /* 开局胡萝卜种子 */

/* ---- 出售箱（位于出生点东侧草地，目标格对准它按动作键全卖）---- */
#define SHIPPING_BIN_COL 24
#define SHIPPING_BIN_ROW 13

/* ---- LPC 角色精灵规格（walkcycle 图集：4行x9列）---- */
#define LPC_FRAME_SIZE      64   /* 单帧尺寸 */
#define LPC_IDLE_FRAME      0    /* 第0列为站立帧 */
#define LPC_WALK_FIRST      1    /* 行走帧段：第1-8列 */
#define LPC_WALK_FRAMES     8
#define LPC_WALK_FPS        14.0f
#define LPC_ROW_UP          0    /* 图集行号与朝向的对应 */
#define LPC_ROW_LEFT        1
#define LPC_ROW_DOWN        2
#define LPC_ROW_RIGHT       3

/* ---- 物品栏 ---- */
#define INV_SLOTS     8   /* 热键栏格数（星露谷风格，玩家自由安排）*/

/* ---- 商店小屋（建筑左上角格：行 9 列 5，宽 4 高 2）---- */
#define SHOP_BLDG_COL 5
#define SHOP_BLDG_ROW 9
#define SHOP_BLDG_W   4
#define SHOP_BLDG_H   2

/* ---- 农田 ---- */
/* 锄地后无作物状态下，超过此天数土地自动恢复未开垦 */
#define SOIL_DRY_REVERT_DAYS 3

/* ---- 钓鱼（模块 E）---- */
#define FISHING_WAIT_MIN    2.0f  /* 等待咬钩最短秒数 */
#define FISHING_WAIT_MAX    5.0f  /* 等待咬钩最长秒数 */
#define FISHING_BITE_WINDOW 1.5f  /* 咬钩后的收杆窗口（秒） */
#define FISHING_REEL_TIME   0.4f  /* 收杆动画时长（秒） */
#define FISHING_BAR_W       220   /* 进度条宽度（屏幕像素） */
#define FISHING_BAR_H       16    /* 进度条高度（屏幕像素） */

#endif /* CORE_CONFIG_H */
