/*
 * map/map.h - 瓦片地图
 * 负责地图数据的初始化、绘制与通行判定。
 */
#ifndef MAP_MAP_H
#define MAP_MAP_H

#include "core/types.h"

void     map_init(TileMap *map);
void     map_draw(const TileMap *map);
bool     map_is_walkable(const TileMap *map, Vector2 world_pos);
TileType map_get_tile(const TileMap *map, int col, int row);

#endif /* MAP_MAP_H */
