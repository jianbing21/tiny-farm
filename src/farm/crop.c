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
    [CROP_CARROT]       = { "Carrot",       1, 12,  5  },
    [CROP_TOMATO]       = { "Tomato",       2, 30,  12 },
    [CROP_CORN]         = { "Corn",         3, 55,  20 },
    [CROP_WHEAT]        = { "Wheat",        1, 6,   2  },
    [CROP_PEA]          = { "Pea",          1, 14,  5  },
    [CROP_PEPPER]       = { "Pepper",       2, 35,  11 },
    [CROP_WATERMELON]   = { "Watermelon",   4, 100, 25 },
    [CROP_GRAPE]        = { "Grape",        4, 140, 35 },
    [CROP_COFFEE]       = { "Coffee",       4, 160, 40 },
    [CROP_STARFLOWER]   = { "Star Flower",  5, 180, 45 },
    [CROP_GOLDEN_WHEAT] = { "Golden Wheat", 5, 250, 60 },
    [CROP_CACTUS]       = { "Cactus",       5, 200, 50 },
};

static const CropAtlas s_crop_atlas[CROP_TYPE_COUNT] = {
    [CROP_CARROT]       = { 160, { {  32, 32 }, {  96, 32 }, { 160, 32 }, { 192, 64 } } },
    [CROP_TOMATO]       = { 544, { {  32, 32 }, {  64, 64 }, { 128, 64 }, { 192, 64 } } },
    [CROP_CORN]         = { 992, { {  32, 32 }, {  64, 64 }, { 128, 64 }, { 192, 64 } } },
    /* 新作物暂无 LPC 精灵，x=-1 触发程序化绘制 */
    [CROP_WHEAT]        = {  -1, { { 0,0 }, { 0,0 }, { 0,0 }, { 0,0 } } },
    [CROP_PEA]          = {  -1, { { 0,0 }, { 0,0 }, { 0,0 }, { 0,0 } } },
    [CROP_PEPPER]       = {  -1, { { 0,0 }, { 0,0 }, { 0,0 }, { 0,0 } } },
    [CROP_WATERMELON]   = {  -1, { { 0,0 }, { 0,0 }, { 0,0 }, { 0,0 } } },
    [CROP_GRAPE]        = {  -1, { { 0,0 }, { 0,0 }, { 0,0 }, { 0,0 } } },
    [CROP_COFFEE]       = {  -1, { { 0,0 }, { 0,0 }, { 0,0 }, { 0,0 } } },
    [CROP_STARFLOWER]   = {  -1, { { 0,0 }, { 0,0 }, { 0,0 }, { 0,0 } } },
    [CROP_GOLDEN_WHEAT] = {  -1, { { 0,0 }, { 0,0 }, { 0,0 }, { 0,0 } } },
    [CROP_CACTUS]       = {  -1, { { 0,0 }, { 0,0 }, { 0,0 }, { 0,0 } } },
};

const CropDef *crop_get_def(CropType type)
{
    return &s_crop_defs[type];
}

/* 程序化作物颜色（无精灵时的回退） */
static Color s_crop_colors[] = {
    [CROP_CARROT]       = ORANGE,
    [CROP_TOMATO]       = RED,
    [CROP_CORN]         = YELLOW,
    [CROP_WHEAT]        = GOLD,
    [CROP_PEA]          = GREEN,
    [CROP_PEPPER]       = (Color){ 200, 50, 30, 255 },
    [CROP_WATERMELON]   = (Color){ 50, 180, 80, 255 },
    [CROP_GRAPE]        = PURPLE,
    [CROP_COFFEE]       = (Color){ 120, 70, 40, 255 },
    [CROP_STARFLOWER]   = (Color){ 255, 220, 60, 255 },
    [CROP_GOLDEN_WHEAT] = (Color){ 255, 200, 0, 255 },
    [CROP_CACTUS]       = (Color){ 60, 140, 80, 255 },
};

/* 程序化作物短标签（2 字符以内） */
static const char *s_crop_labels[] = {
    [CROP_CARROT]       = "C",
    [CROP_TOMATO]       = "T",
    [CROP_CORN]         = "K",
    [CROP_WHEAT]        = "W",
    [CROP_PEA]          = "P",
    [CROP_PEPPER]       = "H",
    [CROP_WATERMELON]   = "M",
    [CROP_GRAPE]        = "G",
    [CROP_COFFEE]       = "F",
    [CROP_STARFLOWER]   = "S",
    [CROP_GOLDEN_WHEAT] = "$",
    [CROP_CACTUS]       = "X",
};

void crop_draw(CropType type, int stage, int tile_col, int tile_row)
{
    const CropAtlas *atlas = &s_crop_atlas[type];

    if (atlas->x < 0) {
        /* 程序化绘制：彩色矩形 + 标签 */
        float grow = 0.3f + 0.7f * (float)(stage + 1) / (float)CROP_STAGES;
        int   cx   = tile_col * TILE_SIZE;
        int   cy   = tile_row * TILE_SIZE;
        int   sz   = (int)(TILE_SIZE * grow);
        DrawRectangle(cx + (TILE_SIZE - sz) / 2,
                      cy + TILE_SIZE - sz,
                      sz, sz, Fade(s_crop_colors[type], 0.85f));
        DrawText(s_crop_labels[type], cx + 8, cy + TILE_SIZE - 18, 16, WHITE);
        return;
    }

    const CropAtlasStage *st = &atlas->stages[stage];
    Rectangle src = { (float)atlas->x, (float)st->y, TILE_SIZE, (float)st->h };
    Vector2   pos = {
        (float)(tile_col * TILE_SIZE),
        (float)((tile_row + 1) * TILE_SIZE - st->h),
    };
    DrawTextureRec(asset_get_texture(ASSET_ID_CROPS), src, pos, WHITE);
}

void crop_draw_icon(CropType type, Rectangle dest)
{
    const CropAtlas *atlas = &s_crop_atlas[type];

    if (atlas->x < 0) {
        /* 程序化绘制：彩色矩形 + 标签 */
        DrawRectangleRec(dest, Fade(s_crop_colors[type], 0.7f));
        DrawRectangleLinesEx(dest, 1.0f, Fade(WHITE, 0.35f));
        const char *lbl = s_crop_labels[type];
        int tw = MeasureText(lbl, 14);
        DrawText(lbl,
                 (int)(dest.x + (dest.width  - tw) / 2),
                 (int)(dest.y + (dest.height - 14) / 2),
                 14, WHITE);
        return;
    }

    const CropAtlasStage *st = &atlas->stages[CROP_STAGES - 1];
    Rectangle src   = { (float)atlas->x, (float)st->y, TILE_SIZE, (float)st->h };
    float     scale = dest.height / (float)st->h;

    if (TILE_SIZE * scale > dest.width) {
        scale = dest.width / (float)TILE_SIZE;
    }
    Rectangle out = {
        dest.x + (dest.width - TILE_SIZE * scale) / 2.0f,
        dest.y + (dest.height - st->h * scale) / 2.0f,
        TILE_SIZE * scale,
        st->h * scale,
    };
    DrawTexturePro(asset_get_texture(ASSET_ID_CROPS), src, out,
                   (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
}
