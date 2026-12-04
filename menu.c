#include "editorial.h"

int run_menu(Database *db)
{
    size_t action, number;
    int changed = 0;
    puts("Редакция журналов");
    for (;;) {
        puts("\n1. Показать все статьи\n2. Найти статьи\n3. Добавить статью"
             "\n4. Редактировать статью\n5. Удалить статью\n0. Сохранить и выйти");
        if (!ask_number("Ваш выбор: ", 0, 5, &action) || action == 0)
            break;
        if (action == 1) {
            show_all(db);
        } else if (action == 3) {
            Article article;
            if (!enter_article(&article))
                break;
            if (append_article(db, &article)) {
                puts("Статья добавлена.");
                changed = 1;
            } else {
                puts("Недостаточно памяти для новой статьи.");
            }
        } else if (!db->count) {
            puts("База статей пуста.");
        } else if (action == 2) {
            search_articles(db);
        } else {
            show_all(db);
            if (!ask_number("Номер статьи (0 — отмена): ", 0, db->count, &number))
                break;
            if (!number)
                continue;
            if (action == 4) {
                Article replacement;
                puts("Введите обновлённые данные статьи.");
                if (!enter_article(&replacement))
                    break;
                db->items[number - 1] = replacement;
                puts("Статья изменена.");
            } else {
                remove_article(db, number - 1);
                puts("Статья удалена.");
            }
            changed = 1;
        }
    }
    if (changed && !save_database(db)) {
        fputs("Ошибка сохранения articles.txt.\n", stderr);
        return 0;
    }
    if (changed)
        puts("Изменения сохранены в articles.txt.");
    return 1;
}
