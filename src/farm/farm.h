/*
 * farm/farm.h - 农田系统
 * 管理每格农田的状态机与上下文交互：
 *   草地 --锄地--> 已锄 --播种--> 有作物 --浇水--> 生长 --成熟--> 收获
 * 浇水规则：每个生长阶段需浇一次水；湿润状态下作物按天生长
 * （由 gametime 模块跨天时驱动），进入下一阶段后土壤回到干燥，
 * 需再次浇水（成熟后可直接收获）。
 */
#ifndef FARM_FARM_H
#define FARM_FARM_H

#include "core/types.h"

void farm_init(FarmField *field);

/* 跨天结算：湿润且未成熟的作物 growth+1 天，达到 stage_days 则进阶并回干。
 * days 为本次跨过的天数（gametime_update 返回值或睡觉跳天） */
void farm_on_day_passed(FarmField *field, int days);

/* 对目标点所在格执行上下文操作（锄/种/浇/收），seed 为当前选中种子。
 * map 用于判断该格地形是否允许开垦；收获物存入 inv。 */
void farm_interact(FarmField *field, const TileMap *map, Inventory *inv,
                   Vector2 target_world, CropType seed);

/* 绘制农田覆盖层（耕地与作物），需在 map_draw 之后、player_draw 之前调用 */
void farm_draw(const FarmField *field);

#endif /* FARM_FARM_H */
