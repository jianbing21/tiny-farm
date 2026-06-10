/*
 * TinyFarm - 入口文件
 * 职责：仅负责启动游戏生命周期，禁止在此添加任何业务逻辑。
 */
#include "core/game.h"

int main(void)
{
    game_init();
    game_run();
    game_shutdown();
    return 0;
}
