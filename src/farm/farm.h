/*
 * farm/farm.h - 农田系统
 * 管理每格农田的状态机与上下文交互：
 *   草地 --锄地--> 已锄 --播种--> 有作物 --浇水--> 生长 --成熟--> 收获
 * 浇水规则：每个生长阶段需浇一次水；湿润状态下作物计时生长，
 * 进入下一阶段后土壤回到干燥，需再次浇水（成熟后可直接收获）。
 * 生长计时目前为实时秒；模块 C（游戏时间）接入后改为按天驱动，
 * 只需替换 farm_update 中 growth 的累加来源。
 */
#ifndef FARM_FARM_H
#define FARM_FARM_H

#include "core/types.h"

void farm_init(FarmField *field);
void farm_update(FarmField *field, float dt);

/* 对目标点所在格执行上下文操作（锄/种/浇/收），seed 为当前选中种子。
 * map 用于判断该格地形是否允许开垦。 */
void farm_interact(FarmField *field, const TileMap *map,
                   Vector2 target_world, CropType seed);

/* 绘制农田覆盖层（耕地与作物），需在 map_draw 之后、player_draw 之前调用 */
void farm_draw(const FarmField *field);

/* 简易收获仓库（模块 D 背包/经济系统就绪后迁移） */
int farm_get_harvest_count(CropType type);

#endif /* FARM_FARM_H */
