#include "gametime/gametime.h"

void gametime_init(GameTime *t)
{
    t->day       = 1;
    t->day_timer = 0.0f;
}

int gametime_update(GameTime *t, float dt)
{
    int days_passed = 0;

    t->day_timer += dt;
    while (t->day_timer >= DAY_LENGTH_SECONDS) {
        t->day_timer -= DAY_LENGTH_SECONDS;
        t->day       += 1;
        days_passed  += 1;
    }
    return days_passed;
}

void gametime_skip_to_next_day(GameTime *t)
{
    t->day      += 1;
    t->day_timer = 0.0f;
}

Season gametime_get_season(const GameTime *t)
{
    return (Season)(((t->day - 1) / DAYS_PER_SEASON) % SEASON_COUNT);
}

int gametime_get_day_of_season(const GameTime *t)
{
    return (t->day - 1) % DAYS_PER_SEASON + 1;
}

float gametime_get_hour(const GameTime *t)
{
    return t->day_timer / DAY_LENGTH_SECONDS * 24.0f;
}

const char *gametime_season_name(Season s)
{
    static const char *names[SEASON_COUNT] = {
        "Spring", "Summer", "Autumn", "Winter",
    };
    return names[s];
}
