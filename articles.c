#include "editorial.h"
#include <string.h>

void show_article(const Article *a, size_t number)
{
    printf("[%zu] %s\n    Автор: %s\n    Журнал: %s\n    Рубрика: %s\n",
           number, a->title, a->author, a->journal, a->section);
}

void show_all(const Database *db)
{
    if (!db->count)
        puts("База статей пуста.");
    for (size_t i = 0; i < db->count; i++)
        show_article(&db->items[i], i + 1);
}

int enter_article(Article *a)
{
    return ask_text("Название статьи: ", a->title, 0)
        && ask_text("Автор: ", a->author, 0)
        && ask_text("Журнал: ", a->journal, 0)
        && ask_text("Рубрика: ", a->section, 0);
}

void search_articles(const Database *db)
{
    char journal[FIELD_SIZE], author[FIELD_SIZE];
    puts("Введите фрагмент с учётом регистра. Enter пропускает поле.");
    if (!ask_text("Журнал: ", journal, 1) || !ask_text("Автор: ", author, 1))
        return;
    if (!journal[0] && !author[0]) {
        puts("Для поиска заполните хотя бы одно поле.");
        return;
    }
    size_t found = 0;
    for (size_t i = 0; i < db->count; i++) {
        const Article *a = &db->items[i];
        if (strstr(a->journal, journal) && strstr(a->author, author)) {
            show_article(a, i + 1);
            found++;
        }
    }
    printf("Найдено статей: %zu\n", found);
}
