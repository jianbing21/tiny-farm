/*
 * render/sprite.h - 精灵帧动画子系统
 * 操作 SpriteAnim 结构（定义于 core/types.h），供所有需要帧动画的
 * 实体复用（玩家、NPC、动物、作物特效等）。
 * 动画以「帧段」为单位：图集某一行中 [first_frame, first_frame+count) 区间循环。
 */
#ifndef RENDER_SPRITE_H
#define RENDER_SPRITE_H

#include "core/types.h"

/* 初始化动画：绑定图集纹理并设定帧尺寸与播放速度 */
void sprite_anim_init(SpriteAnim *anim, Texture2D texture,
                      int frame_w, int frame_h, float fps);

/* 播放指定帧段（重复请求同一帧段不会重置进度） */
void sprite_anim_play(SpriteAnim *anim, int row, int first_frame, int frame_count);

void sprite_anim_update(SpriteAnim *anim, float dt);

/* 以 anchor（脚底中心）为锚点绘制当前帧 */
void sprite_anim_draw(const SpriteAnim *anim, Vector2 anchor);

#endif /* RENDER_SPRITE_H */
