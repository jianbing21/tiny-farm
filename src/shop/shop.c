#include "shop/shop.h"

#include <stdio.h>

#include "raylib.h"
#include "core/config.h"
#include "asset/asset.h"
#include "inventory/inventory.h"
#include "item/item.h"

/* chest.png（LPC base）中关盖箱所在格 */
#define CHEST_CLOSED_COL 0
#define CHEST_CLOSED_ROW 0

/* ---- 商品目录 ---- */
typedef struct ShopEntry {
    ItemType    type;
    int         price;
} ShopEntry;

static const ShopEntry s_shop_items[SHOP_ITEM_COUNT] = {
    { ITEM_SEED_CARROT,       5  },
    { ITEM_SEED_TOMATO,       12 },
    { ITEM_SEED_CORN,         20 },
    { ITEM_SEED_WHEAT,        2  },
    { ITEM_SEED_PEA,          5  },
    { ITEM_SEED_PEPPER,       11 },
    { ITEM_SEED_WATERMELON,   25 },
    { ITEM_SEED_GRAPE,        35 },
    { ITEM_SEED_COFFEE,       40 },
    { ITEM_SEED_STARFLOWER,   45 },
    { ITEM_SEED_GOLDEN_WHEAT, 60 },
    { ITEM_SEED_CACTUS,       50 },
};

/* ---- 出售箱 ---- */

bool shop_is_bin_at(Vector2 world)
{
    int c = (int)(world.x / TILE_SIZE);
    int r = (int)(world.y / TILE_SIZE);
    return c == SHIPPING_BIN_COL && r == SHIPPING_BIN_ROW;
}

int shop_sell_all(Inventory *inv)
{
    int gained = 0;
    for (int i = 0; i < INV_SLOTS; ++i) {
        Item *slot = &inv->slots[i];
        if (slot->type == ITEM_NONE || slot->count == 0) continue;
        int price = item_sell_price(slot->type);
        if (price > 0) {
            gained     += slot->count * price;
            slot->type  = ITEM_NONE;
            slot->count = 0;
        }
    }
    inventory_add_coins(inv, gained);
    return gained;
}

void shop_draw_bin(void)
{
    const Rectangle src = {
        CHEST_CLOSED_COL * TILE_SIZE, CHEST_CLOSED_ROW * TILE_SIZE,
        TILE_SIZE, TILE_SIZE,
    };
    Vector2 pos = {
        (float)(SHIPPING_BIN_COL * TILE_SIZE),
        (float)(SHIPPING_BIN_ROW * TILE_SIZE),
    };
    DrawTextureRec(asset_get_texture(ASSET_ID_TILE_CHEST), src, pos, WHITE);
}

/* ---- 商店建筑 ---- */

bool shop_is_building_at(Vector2 world)
{
    int c = (int)(world.x / TILE_SIZE);
    int r = (int)(world.y / TILE_SIZE);
    return c >= SHOP_BLDG_COL && c < SHOP_BLDG_COL + SHOP_BLDG_W
        && r >= SHOP_BLDG_ROW && r < SHOP_BLDG_ROW + SHOP_BLDG_H;
}

void shop_draw_building(void)
{
    const int bx = SHOP_BLDG_COL * TILE_SIZE;
    const int by = SHOP_BLDG_ROW * TILE_SIZE;
    const int bw = SHOP_BLDG_W   * TILE_SIZE;
    const int bh = SHOP_BLDG_H   * TILE_SIZE;

    /* 屋顶行（上半部）*/
    DrawRectangle(bx, by, bw, TILE_SIZE,
                  (Color){ 120, 60, 30, 255 });
    DrawRectangle(bx + 2, by + 2, bw - 4, TILE_SIZE - 4,
                  (Color){ 150, 75, 35, 255 });

    /* 墙壁行（下半部）*/
    DrawRectangle(bx, by + TILE_SIZE, bw, TILE_SIZE,
                  (Color){ 200, 170, 120, 255 });

    /* 门（中央 2 格宽，下半部）*/
    int door_x = bx + (bw - TILE_SIZE) / 2;
    DrawRectangle(door_x, by + TILE_SIZE, TILE_SIZE, TILE_SIZE,
                  (Color){ 100, 55, 20, 255 });
    DrawRectangle(door_x + 4, by + TILE_SIZE + 4,
                  TILE_SIZE - 8, TILE_SIZE - 8,
                  (Color){ 80, 40, 15, 255 });

    /* 轮廓 */
    DrawRectangleLinesEx(
        (Rectangle){ (float)bx, (float)by, (float)bw, (float)bh },
        2.0f, (Color){ 60, 30, 10, 255 });

    /* 招牌 */
    const char *sign = "SHOP";
    int tw = MeasureText(sign, 14);
    DrawText(sign, bx + (bw - tw) / 2, by - 18, 14,
             (Color){ 255, 230, 100, 255 });
}

/* ---- ShopContext ---- */

void shop_ctx_init(ShopContext *ctx)
{
    ctx->is_open = false;
    ctx->cursor  = 0;
    ctx->scroll  = 0;
}

bool shop_ctx_is_open(const ShopContext *ctx)
{
    return ctx->is_open;
}

void shop_ctx_open(ShopContext *ctx)
{
    ctx->is_open = true;
    ctx->cursor  = 0;
    ctx->scroll  = 0;
}

void shop_ctx_close(ShopContext *ctx)
{
    ctx->is_open = false;
}

bool shop_buy_item(Inventory *inv, int index)
{
    if (index < 0 || index >= SHOP_ITEM_COUNT) return false;
    if (!inventory_spend_coins(inv, s_shop_items[index].price)) return false;
    if (!inventory_add_item(inv, s_shop_items[index].type, 1)) {
        /* 背包满，退款 */
        inventory_add_coins(inv, s_shop_items[index].price);
        return false;
    }
    return true;
}

static void shop_scroll_to_cursor(ShopContext *ctx)
{
    if (ctx->cursor < ctx->scroll) {
        ctx->scroll = ctx->cursor;
    } else if (ctx->cursor >= ctx->scroll + SHOP_VISIBLE_ROWS) {
        ctx->scroll = ctx->cursor - SHOP_VISIBLE_ROWS + 1;
    }
}

const char *shop_ctx_update(ShopContext *ctx, Inventory *inv)
{
    if (!ctx->is_open) return NULL;

    if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) {
        ctx->cursor = (ctx->cursor + SHOP_ITEM_COUNT - 1) % SHOP_ITEM_COUNT;
        shop_scroll_to_cursor(ctx);
    }
    if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) {
        ctx->cursor = (ctx->cursor + 1) % SHOP_ITEM_COUNT;
        shop_scroll_to_cursor(ctx);
    }
    if (IsKeyPressed(KEY_ESCAPE)) {
        ctx->is_open = false;
        return NULL;
    }
    if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
        if (shop_buy_item(inv, ctx->cursor)) {
            static char s_msg[48];
            snprintf(s_msg, sizeof(s_msg), "Bought %s! (-%dg)",
                     item_name(s_shop_items[ctx->cursor].type),
                     s_shop_items[ctx->cursor].price);
            return s_msg;
        }
        if (inv->coins < s_shop_items[ctx->cursor].price) {
            return "Not enough coins!";
        }
        return "Inventory full!";
    }
    return NULL;
}

/* ---- 商店覆层 UI ---- */

#define SHOP_PANEL_W  300
#define SHOP_PANEL_H  280
#define SHOP_ROW_H    38
#define SHOP_FONT_LG  22
#define SHOP_FONT_SM  16

void shop_ctx_draw(const ShopContext *ctx, const Inventory *inv)
{
    if (!ctx->is_open) return;

    const int px = (SCREEN_WIDTH  - SHOP_PANEL_W) / 2;
    const int py = (SCREEN_HEIGHT - SHOP_PANEL_H) / 2;

    /* 半透明背景遮罩 */
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.35f));

    /* 面板背景 */
    DrawRectangle(px, py, SHOP_PANEL_W, SHOP_PANEL_H, (Color){ 30, 20, 10, 230 });
    DrawRectangleLinesEx(
        (Rectangle){ (float)px, (float)py,
                     (float)SHOP_PANEL_W, (float)SHOP_PANEL_H },
        2.0f, (Color){ 200, 160, 80, 255 });

    /* 标题 */
    const char *title = "SEED SHOP";
    int tw = MeasureText(title, SHOP_FONT_LG);
    DrawText(title, px + (SHOP_PANEL_W - tw) / 2, py + 12,
             SHOP_FONT_LG, (Color){ 255, 230, 100, 255 });

    /* 分割线 */
    DrawLine(px + 12, py + 40, px + SHOP_PANEL_W - 12, py + 40,
             Fade(RAYWHITE, 0.25f));

    /* 上方滚动指示 */
    if (ctx->scroll > 0) {
        DrawText("... more ...", px + SHOP_PANEL_W / 2 - 40, py + 46, 12,
                 Fade(RAYWHITE, 0.35f));
    }

    /* 商品列表（仅可见行）*/
    int visible_end = ctx->scroll + SHOP_VISIBLE_ROWS;
    if (visible_end > SHOP_ITEM_COUNT) visible_end = SHOP_ITEM_COUNT;

    for (int vi = ctx->scroll; vi < visible_end; ++vi) {
        int item_y = py + 60 + (vi - ctx->scroll) * SHOP_ROW_H;
        bool sel   = (vi == ctx->cursor);
        Color fg   = sel ? GOLD : Fade(RAYWHITE, 0.75f);

        if (sel) {
            DrawRectangle(px + 8, item_y - 2,
                          SHOP_PANEL_W - 16, SHOP_FONT_SM + 8,
                          Fade(GOLD, 0.15f));
        }
        /* 光标 */
        DrawText(sel ? ">" : " ", px + 14, item_y, SHOP_FONT_SM, fg);

        /* 名称 */
        DrawText(item_name(s_shop_items[vi].type),
                 px + 30, item_y, SHOP_FONT_SM, fg);

        /* 价格（右对齐）*/
        char price_str[16];
        snprintf(price_str, sizeof(price_str), "%dg", s_shop_items[vi].price);
        int pw = MeasureText(price_str, SHOP_FONT_SM);
        DrawText(price_str, px + SHOP_PANEL_W - pw - 16, item_y,
                 SHOP_FONT_SM, sel ? GOLD : LIME);
    }

    /* 下方滚动指示 */
    if (visible_end < SHOP_ITEM_COUNT) {
        DrawText("... more ...", px + SHOP_PANEL_W / 2 - 40,
                 py + 60 + SHOP_VISIBLE_ROWS * SHOP_ROW_H + 2, 12,
                 Fade(RAYWHITE, 0.35f));
    }

    /* 分割线 */
    DrawLine(px + 12, py + SHOP_PANEL_H - 72,
             px + SHOP_PANEL_W - 12, py + SHOP_PANEL_H - 72,
             Fade(RAYWHITE, 0.25f));

    /* 金币 */
    char coin_str[32];
    snprintf(coin_str, sizeof(coin_str), "Coins: %dg", inv->coins);
    DrawText(coin_str, px + 16, py + SHOP_PANEL_H - 60, SHOP_FONT_SM, GOLD);

    /* 操作提示 */
    DrawText("W/S: Select   Space: Buy   Esc: Close",
             px + 16, py + SHOP_PANEL_H - 30, 13, Fade(RAYWHITE, 0.5f));
}
