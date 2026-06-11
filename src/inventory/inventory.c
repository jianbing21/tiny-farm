#include "inventory/inventory.h"

void inventory_init(Inventory *inv)
{
    for (int i = 0; i < INV_SLOTS; ++i) {
        inv->slots[i].type  = ITEM_NONE;
        inv->slots[i].count = 0;
    }
    /* 开局：槽 0 放胡萝卜种子 */
    inv->slots[0].type  = ITEM_SEED_CARROT;
    inv->slots[0].count = PLAYER_START_CARROT_SEEDS;
    inv->active_slot    = 0;
    inv->coins          = PLAYER_START_COINS;
}

bool inventory_add_item(Inventory *inv, ItemType type, int count)
{
    if (type == ITEM_NONE || count <= 0) return false;

    /* 优先叠入同类格 */
    for (int i = 0; i < INV_SLOTS; ++i) {
        if (inv->slots[i].type == type) {
            inv->slots[i].count += count;
            return true;
        }
    }
    /* 没有同类，找空格 */
    for (int i = 0; i < INV_SLOTS; ++i) {
        if (inv->slots[i].type == ITEM_NONE || inv->slots[i].count == 0) {
            inv->slots[i].type  = type;
            inv->slots[i].count = count;
            return true;
        }
    }
    return false; /* 背包已满 */
}

bool inventory_remove_item(Inventory *inv, ItemType type, int count)
{
    if (inventory_count_item(inv, type) < count) return false;

    int remaining = count;
    for (int i = 0; i < INV_SLOTS && remaining > 0; ++i) {
        if (inv->slots[i].type != type) continue;
        if (inv->slots[i].count >= remaining) {
            inv->slots[i].count -= remaining;
            if (inv->slots[i].count == 0) inv->slots[i].type = ITEM_NONE;
            remaining = 0;
        } else {
            remaining -= inv->slots[i].count;
            inv->slots[i].count = 0;
            inv->slots[i].type  = ITEM_NONE;
        }
    }
    return true;
}

int inventory_count_item(const Inventory *inv, ItemType type)
{
    int total = 0;
    for (int i = 0; i < INV_SLOTS; ++i) {
        if (inv->slots[i].type == type) {
            total += inv->slots[i].count;
        }
    }
    return total;
}

Item *inventory_get_active(Inventory *inv)
{
    return &inv->slots[inv->active_slot];
}

void inventory_set_active(Inventory *inv, int slot)
{
    if (slot >= 0 && slot < INV_SLOTS) {
        inv->active_slot = slot;
    }
}

void inventory_add_coins(Inventory *inv, int amount)
{
    inv->coins += amount;
}

bool inventory_spend_coins(Inventory *inv, int amount)
{
    if (inv->coins < amount) return false;
    inv->coins -= amount;
    return true;
}
