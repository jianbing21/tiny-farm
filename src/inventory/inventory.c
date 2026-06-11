#include "inventory/inventory.h"

void inventory_init(Inventory *inv)
{
    for (int i = 0; i < CROP_TYPE_COUNT; ++i) {
        inv->crops[i] = 0;
        inv->seeds[i] = 0;
    }
    for (int i = 0; i < FISH_TYPE_COUNT; ++i) {
        inv->fish[i] = 0;
    }
    inv->seeds[CROP_CARROT] = PLAYER_START_CARROT_SEEDS;
    inv->coins              = PLAYER_START_COINS;
}

void inventory_add_crop(Inventory *inv, CropType type, int count)
{
    inv->crops[type] += count;
}

bool inventory_remove_crop(Inventory *inv, CropType type, int count)
{
    if (inv->crops[type] < count) {
        return false;
    }
    inv->crops[type] -= count;
    return true;
}

int inventory_get_crop(const Inventory *inv, CropType type)
{
    return inv->crops[type];
}

void inventory_add_seed(Inventory *inv, CropType type, int count)
{
    inv->seeds[type] += count;
}

bool inventory_remove_seed(Inventory *inv, CropType type, int count)
{
    if (inv->seeds[type] < count) {
        return false;
    }
    inv->seeds[type] -= count;
    return true;
}

int inventory_get_seed(const Inventory *inv, CropType type)
{
    return inv->seeds[type];
}

void inventory_add_coins(Inventory *inv, int amount)
{
    inv->coins += amount;
}

bool inventory_spend_coins(Inventory *inv, int amount)
{
    if (inv->coins < amount) {
        return false;
    }
    inv->coins -= amount;
    return true;
}

void inventory_add_fish(Inventory *inv, FishType type, int count)
{
    inv->fish[type] += count;
}

bool inventory_remove_fish(Inventory *inv, FishType type, int count)
{
    if (inv->fish[type] < count) {
        return false;
    }
    inv->fish[type] -= count;
    return true;
}

int inventory_get_fish(const Inventory *inv, FishType type)
{
    return inv->fish[type];
}
