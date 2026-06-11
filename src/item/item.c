#include "item/item.h"

#include "raylib.h"
#include "farm/crop.h"
#include "fishing/fishing.h"

bool item_is_seed(ItemType type)
{
    return type >= ITEM_SEED_CARROT && type < ITEM_SEED_CARROT + CROP_TYPE_COUNT;
}

bool item_is_crop(ItemType type)
{
    return type >= ITEM_CROP_CARROT && type < ITEM_CROP_CARROT + CROP_TYPE_COUNT;
}

bool item_is_fish(ItemType type)
{
    return type >= ITEM_FISH_CRUCIAN && type <= ITEM_FISH_BOOT;
}

CropType item_seed_to_crop(ItemType seed)
{
    return (CropType)(seed - ITEM_SEED_CARROT);
}

CropType item_crop_to_croptype(ItemType crop)
{
    return (CropType)(crop - ITEM_CROP_CARROT);
}

FishType item_to_fishtype(ItemType fish)
{
    return (FishType)(fish - ITEM_FISH_CRUCIAN);
}

ItemType item_from_seed(CropType crop)
{
    return (ItemType)(ITEM_SEED_CARROT + (int)crop);
}

ItemType item_from_crop(CropType crop)
{
    return (ItemType)(ITEM_CROP_CARROT + (int)crop);
}

ItemType item_from_fish(FishType fish)
{
    return (ItemType)(ITEM_FISH_CRUCIAN + (int)fish);
}

int item_sell_price(ItemType type)
{
    if (item_is_crop(type)) {
        return crop_get_def(item_crop_to_croptype(type))->sell_price;
    }
    if (item_is_fish(type)) {
        return fish_get_def(item_to_fishtype(type))->sell_price;
    }
    return 0; /* 种子不可售，ITEM_NONE 返回 0 */
}

static const char *const s_item_names[ITEM_TYPE_COUNT] = {
    [ITEM_NONE]                = "Empty",
    [ITEM_SEED_CARROT]         = "Carrot Seed",
    [ITEM_SEED_TOMATO]         = "Tomato Seed",
    [ITEM_SEED_CORN]           = "Corn Seed",
    [ITEM_SEED_WHEAT]          = "Wheat Seed",
    [ITEM_SEED_PEA]            = "Pea Seed",
    [ITEM_SEED_PEPPER]         = "Pepper Seed",
    [ITEM_SEED_WATERMELON]     = "Watermelon Seed",
    [ITEM_SEED_GRAPE]          = "Grape Seed",
    [ITEM_SEED_COFFEE]         = "Coffee Seed",
    [ITEM_SEED_STARFLOWER]     = "Star Flower Seed",
    [ITEM_SEED_GOLDEN_WHEAT]   = "Golden Wheat Seed",
    [ITEM_SEED_CACTUS]         = "Cactus Seed",
    [ITEM_CROP_CARROT]         = "Carrot",
    [ITEM_CROP_TOMATO]         = "Tomato",
    [ITEM_CROP_CORN]           = "Corn",
    [ITEM_CROP_WHEAT]          = "Wheat",
    [ITEM_CROP_PEA]            = "Pea",
    [ITEM_CROP_PEPPER]         = "Pepper",
    [ITEM_CROP_WATERMELON]     = "Watermelon",
    [ITEM_CROP_GRAPE]          = "Grape",
    [ITEM_CROP_COFFEE]         = "Coffee",
    [ITEM_CROP_STARFLOWER]     = "Star Flower",
    [ITEM_CROP_GOLDEN_WHEAT]   = "Golden Wheat",
    [ITEM_CROP_CACTUS]         = "Cactus",
    [ITEM_FISH_CRUCIAN]        = "Crucian",
    [ITEM_FISH_CARP]           = "Carp",
    [ITEM_FISH_BASS]           = "Bass",
    [ITEM_FISH_BOOT]           = "Old Boot",
};

const char *item_name(ItemType type)
{
    if (type < 0 || type >= ITEM_TYPE_COUNT) return "?";
    return s_item_names[type];
}

/* 鱼类图标颜色与符号 */
static Color fish_icon_color(FishType f)
{
    switch (f) {
    case FISH_CRUCIAN: return (Color){ 90,  190, 230, 255 };
    case FISH_CARP:    return (Color){ 80,  200, 100, 255 };
    case FISH_BASS:    return (Color){ 230, 140,  60, 255 };
    default:           return DARKGRAY;
    }
}

static const char *fish_icon_label(FishType f)
{
    switch (f) {
    case FISH_CRUCIAN: return "><>";
    case FISH_CARP:    return "><>";
    case FISH_BASS:    return "><>";
    default:           return "[]";
    }
}

void item_draw_icon(ItemType type, Rectangle dest)
{
    if (type == ITEM_NONE) return;

    if (item_is_seed(type)) {
        /* 种子：作物成熟图标半透明 + 左下 "S" 标记 */
        crop_draw_icon(item_seed_to_crop(type), dest);
        DrawRectangleRec(dest, Fade(BLACK, 0.35f));
        DrawText("S", (int)dest.x + 2, (int)(dest.y + dest.height) - 12,
                 10, LIME);
    } else if (item_is_crop(type)) {
        crop_draw_icon(item_crop_to_croptype(type), dest);
    } else if (item_is_fish(type)) {
        FishType f = item_to_fishtype(type);
        DrawRectangleRec(dest, Fade(fish_icon_color(f), 0.7f));
        DrawRectangleLinesEx(dest, 1.0f, Fade(WHITE, 0.4f));
        const char *lbl = fish_icon_label(f);
        int tw = MeasureText(lbl, 12);
        DrawText(lbl,
                 (int)(dest.x + (dest.width  - tw) / 2),
                 (int)(dest.y + (dest.height - 12) / 2),
                 12, WHITE);
    }
}
