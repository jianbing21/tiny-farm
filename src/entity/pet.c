#include "entity/pet.h"

#include <math.h>

#include "raylib.h"
#include "core/config.h"

#define PET_FOLLOW_DIST (TILE_SIZE * 1.8f) /* 超过此距离开始跟随 */
#define PET_LEASH_DIST  (TILE_SIZE * 9.0f) /* 超过此距离直接传送 */
#define PET_MOVE_SPEED  100.0f             /* 像素/秒 */

void pet_init(Pet *pet, Vector2 spawn)
{
    pet->pos        = (Vector2){ spawn.x + TILE_SIZE * 1.5f, spawn.y };
    pet->anim_timer = 0.0f;
}

void pet_update(Pet *pet, Vector2 player_pos, float dt)
{
    pet->anim_timer += dt;

    float dx   = player_pos.x - pet->pos.x;
    float dy   = player_pos.y - pet->pos.y;
    float dist = sqrtf(dx * dx + dy * dy);

    if (dist > PET_LEASH_DIST) {
        pet->pos = player_pos;
        return;
    }
    if (dist > PET_FOLLOW_DIST) {
        /* 距离越远跑越快（最多 2.5×），形成弹簧追随效果 */
        float excess = dist - PET_FOLLOW_DIST;
        float speed  = PET_MOVE_SPEED * (1.0f + excess / TILE_SIZE);
        if (speed > PET_MOVE_SPEED * 2.5f) speed = PET_MOVE_SPEED * 2.5f;
        pet->pos.x += (dx / dist) * speed * dt;
        pet->pos.y += (dy / dist) * speed * dt;
    }
}

bool pet_is_at(const Pet *pet, Vector2 target_world)
{
    int tc = (int)(target_world.x / TILE_SIZE);
    int tr = (int)(target_world.y / TILE_SIZE);
    int pc = (int)(pet->pos.x / TILE_SIZE);
    int pr = (int)(pet->pos.y / TILE_SIZE);
    return tc == pc && tr == pr;
}

const char *pet_interact(void)
{
    static const char *s_msgs[] = {
        "Oink~",
        "*happy grunt*",
        "Oink oink!",
        "*wags tiny tail*",
        "*nuzzles your boot*",
        "Bwee!!",
        "*sniffs around*",
        "Squee~",
    };
    return s_msgs[GetRandomValue(0, 7)];
}

/* ---- 像素猪绘制（前视角，锚点=脚底中心）---- */
void pet_draw(const Pet *pet)
{
    /* 待机时上下小幅摆动（±1 像素）*/
    int bob = (int)(sinf(pet->anim_timer * 3.2f) * 1.0f);

    int x = (int)pet->pos.x;
    int y = (int)pet->pos.y + bob;

    /* 粉嫩猪色系 */
    Color c_pink  = { 255, 185, 200, 255 }; /* 主体 */
    Color c_dark  = { 220, 130, 155, 255 }; /* 深粉（耳内/鼻孔/尾巴）*/
    Color c_snout = { 230, 150, 170, 255 }; /* 口鼻部 */
    Color c_eye   = {  35,  15,  15, 255 }; /* 眼睛 */

    /* 耳朵 */
    DrawRectangle(x - 8, y - 24, 5, 7, c_pink);
    DrawRectangle(x + 3, y - 24, 5, 7, c_pink);
    DrawRectangle(x - 7, y - 23, 3, 4, c_dark); /* 耳内 */
    DrawRectangle(x + 4, y - 23, 3, 4, c_dark);

    /* 头部 */
    DrawRectangle(x - 8, y - 19, 16, 13, c_pink);

    /* 眼睛 */
    DrawRectangle(x - 5, y - 16, 3, 3, c_eye);
    DrawRectangle(x + 2, y - 16, 3, 3, c_eye);

    /* 口鼻部 */
    DrawRectangle(x - 5, y - 10, 10, 6, c_snout);
    DrawRectangle(x - 3, y - 8,  2,  2, c_dark); /* 左鼻孔 */
    DrawRectangle(x + 1, y - 8,  2,  2, c_dark); /* 右鼻孔 */

    /* 身体 */
    DrawRectangle(x - 9, y - 7, 18, 11, c_pink);

    /* 卷尾巴（右侧）*/
    DrawRectangle(x + 8,  y - 4, 3, 5, c_dark);
    DrawRectangle(x + 9,  y - 6, 3, 3, c_dark);
    DrawRectangle(x + 10, y - 7, 2, 2, c_dark);
}
