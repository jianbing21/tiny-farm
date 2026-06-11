/*
 * save/save.h - 存档读写
 * 存档路径：save/save.dat（二进制）；不存在时 save_exists 返回 false。
 * SAVE_VERSION=3：12 种作物扩展后旧存档自动失效。
 */
#ifndef SAVE_SAVE_H
#define SAVE_SAVE_H

#include <stdbool.h>
#include "core/types.h"

#define SAVE_VERSION 3

typedef struct SaveData {
    int       version;
    GameTime  time;
    Inventory inventory; /* 含 active_slot */
    FarmField farm;
    Vector2   player_pos;
    Direction player_facing;
} SaveData;

bool save_exists(void);
bool save_write(const SaveData *data);
bool save_read(SaveData *out); /* 失败（文件不存在/版本不符）返回 false */

#endif /* SAVE_SAVE_H */
