#include "editorial.h"
#include <errno.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

int append_article(Database *db, const Article *article)
{
    if (db->count == db->capacity) {
        if (db->capacity > SIZE_MAX / sizeof(Article) / 2)
            return 0;
        size_t capacity = db->capacity ? db->capacity * 2 : 8;
        Article *items = realloc(db->items, capacity * sizeof(*items));
        if (!items)
            return 0;
        db->items = items;
        db->capacity = capacity;
    }
    db->items[db->count++] = *article;
    return 1;
}

void remove_article(Database *db, size_t index)
{
    memmove(db->items + index, db->items + index + 1,
            (db->count - index - 1) * sizeof(Article));
    db->count--;
}

int load_database(Database *db)
{
    FILE *file = fopen(DATABASE_FILE, "r");
    if (!file)
        return errno == ENOENT;
    Article a;
    int status;
    while ((status = read_line(file, a.title, FIELD_SIZE)) == 1) {
        if (!a.title[0] || read_line(file, a.author, FIELD_SIZE) != 1 || !a.author[0]
            || read_line(file, a.journal, FIELD_SIZE) != 1 || !a.journal[0]
            || read_line(file, a.section, FIELD_SIZE) != 1 || !a.section[0]
            || !append_article(db, &a)) {
            status = -1;
            break;
        }
    }
    int ok = status == 0 && !ferror(file);
    fclose(file);
    return ok;
}

int save_database(const Database *db)
{
    const char *temporary = DATABASE_FILE ".tmp";
    FILE *file = fopen(temporary, "w");
    if (!file)
        return 0;
    int ok = 1;
    for (size_t i = 0; i < db->count; i++) {
        const Article *a = &db->items[i];
        if (fprintf(file, "%s\n%s\n%s\n%s\n", a->title, a->author,
                    a->journal, a->section) < 0) {
            ok = 0;
            break;
        }
    }
    if (fclose(file) != 0)
        ok = 0;
    if (ok) {
#ifdef _WIN32
        ok = MoveFileExA(temporary, DATABASE_FILE, MOVEFILE_REPLACE_EXISTING) != 0;
#else
        ok = rename(temporary, DATABASE_FILE) == 0;
#endif
    }
    if (!ok)
        remove(temporary);
    return ok;
}
