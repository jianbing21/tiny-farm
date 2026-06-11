#include "save/save.h"

#include <stdio.h>
#include <string.h>

#define SAVE_PATH "save/save.dat"
#define SAVE_MAGIC 0x54494E59u  /* "TINY" */

/* 文件格式：[magic:4][SaveData:N] */

bool save_exists(void)
{
    FILE *f = fopen(SAVE_PATH, "rb");
    if (!f) return false;
    fclose(f);
    return true;
}

bool save_write(const SaveData *data)
{
    FILE *f = fopen(SAVE_PATH, "wb");
    if (!f) return false;

    unsigned int magic = SAVE_MAGIC;
    fwrite(&magic, sizeof(magic), 1, f);
    fwrite(data,   sizeof(*data), 1, f);
    fclose(f);
    return true;
}

bool save_read(SaveData *out)
{
    FILE *f = fopen(SAVE_PATH, "rb");
    if (!f) return false;

    unsigned int magic = 0;
    fread(&magic, sizeof(magic), 1, f);
    if (magic != SAVE_MAGIC) {
        fclose(f);
        return false;
    }

    SaveData tmp;
    size_t n = fread(&tmp, sizeof(tmp), 1, f);
    fclose(f);
    if (n != 1 || tmp.version != SAVE_VERSION) return false;

    *out = tmp;
    return true;
}
