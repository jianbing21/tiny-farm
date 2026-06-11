/*
 * entity/pet.h - 宠物猪
 * 跟随玩家；按 Space 朝向宠物所在格交互，显示随机消息。
 */
#ifndef ENTITY_PET_H
#define ENTITY_PET_H

#include <stdbool.h>
#include "core/types.h"

typedef struct Pet {
    Vector2 pos;
    float   anim_timer; /* 用于待机摆动动画 */
} Pet;

void        pet_init(Pet *pet, Vector2 spawn);
void        pet_update(Pet *pet, Vector2 player_pos, float dt);
bool        pet_is_at(const Pet *pet, Vector2 target_world);
const char *pet_interact(void);       /* 返回随机互动消息 */
void        pet_draw(const Pet *pet); /* 在世界坐标系绘制 */

#endif /* ENTITY_PET_H */
