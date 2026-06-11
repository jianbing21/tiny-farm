#include "farm/crop.h"
#include "asset/asset.h"

/*
 * [LPC] Crops 图集（assets/sprites/crops.png, 1024x1024）坐标说明：
 * 每种作物占一列（32 宽），自上而下为生长阶段；
 * 阶段 1 为 32 高小苗，后续阶段为 64 高、底部贴段底边。
 * 以下坐标经逐格放大勘察确认（2026-06-11）。
 */
typedef struct CropAtlasStage {
    int y; /* 源矩形 y */
    int h; /* 源矩形高（32 或 64） */
} CropAtlasStage;

typedef struct CropAtlas {
    int            x; /* 作物所在列的源 x */
    CropAtlasStage stages[CROP_STAGES];
} CropAtlas;

/* 平衡基准：周期越长收益越高（种子价 < 总收益，保证回本） */
static const CropDef s_crop_defs[CROP_TYPE_COUNT] = {
    [CROP_CARROT] = { "Carrot", 10.0f, 1, 12, 5  },
    [CROP_TOMATO] = { "Tomato", 20.0f, 2, 30, 12 },
    [CROP_CORN]   = { "Corn",   30.0f, 3, 55, 20 },
};

static const CropAtlas s_crop_atlas[CROP_TYPE_COUNT] = {
    [CROP_CARROT] = { 160, { {  32, 32 }, {  96, 32 }, { 160, 32 }, { 192, 64 } } },
    [CROP_TOMATO] = { 544, { {  32, 32 }, {  64, 64 }, { 128, 64 }, { 192, 64 } } },
    [CROP_CORN]   = { 992, { {  32, 32 }, {  64, 64 }, { 128, 64 }, { 192, 64 } } },
};

const CropDef *crop_get_def(CropType type)
{
    return &s_crop_defs[type];
}

void crop_draw(CropType type, int stage, int tile_col, int tile_row)
{
    const CropAtlas      *atlas = &s_crop_atlas[type];
    const CropAtlasStage *st    = &atlas->stages[stage];

    Rectangle src = { (float)atlas->x, (float)st->y, TILE_SIZE, (float)st->h };
    Vector2   pos = {
        (float)(tile_col * TILE_SIZE),
        (float)((tile_row + 1) * TILE_SIZE - st->h), /* 底部对齐瓦片底边 */
    };
    DrawTextureRec(asset_get_texture(ASSET_ID_CROPS), src, pos, WHITE);
}
