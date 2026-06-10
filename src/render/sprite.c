#include "render/sprite.h"

void sprite_anim_init(SpriteAnim *anim, Texture2D texture,
                      int frame_w, int frame_h, float fps)
{
    anim->texture     = texture;
    anim->frame_w     = frame_w;
    anim->frame_h     = frame_h;
    anim->row         = 0;
    anim->first_frame = 0;
    anim->frame_count = 1;
    anim->frame       = 0;
    anim->fps         = fps;
    anim->timer       = 0.0f;
}

void sprite_anim_play(SpriteAnim *anim, int row, int first_frame, int frame_count)
{
    if (anim->row == row && anim->first_frame == first_frame &&
        anim->frame_count == frame_count) {
        return; /* 同一帧段继续播放，不打断进度 */
    }
    anim->row         = row;
    anim->first_frame = first_frame;
    anim->frame_count = frame_count;
    anim->frame       = 0;
    anim->timer       = 0.0f;
}

void sprite_anim_update(SpriteAnim *anim, float dt)
{
    anim->timer += dt;
    float frame_time = 1.0f / anim->fps;

    while (anim->timer >= frame_time) {
        anim->timer -= frame_time;
        anim->frame  = (anim->frame + 1) % anim->frame_count;
    }
}

void sprite_anim_draw(const SpriteAnim *anim, Vector2 anchor)
{
    Rectangle src = {
        (float)((anim->first_frame + anim->frame) * anim->frame_w),
        (float)(anim->row * anim->frame_h),
        (float)anim->frame_w,
        (float)anim->frame_h,
    };
    Vector2 top_left = {
        anchor.x - anim->frame_w / 2.0f,
        anchor.y - anim->frame_h,
    };
    DrawTextureRec(anim->texture, src, top_left, WHITE);
}
