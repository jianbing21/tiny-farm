/*
 * entity/player.h - 玩家实体
 * 负责玩家的移动、碰撞与绘制。后续 NPC、动物等实体同样放在 entity 目录。
 */
#ifndef ENTITY_PLAYER_H
#define ENTITY_PLAYER_H

#include "core/types.h"

void player_init(Player *player);
void player_update(Player *player, const TileMap *map, float dt);
void player_draw(const Player *player);

/* 玩家面向方向前方一格的世界坐标点（用于农耕等交互的目标格判定） */
Vector2 player_get_target_point(const Player *player);

#endif /* ENTITY_PLAYER_H */
