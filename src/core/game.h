/*
 * core/game.h - 游戏生命周期
 * 负责组装各模块并驱动主循环，是唯一允许依赖所有模块的地方。
 */
#ifndef CORE_GAME_H
#define CORE_GAME_H

void game_init(void);
void game_run(void);
void game_shutdown(void);

#endif /* CORE_GAME_H */
