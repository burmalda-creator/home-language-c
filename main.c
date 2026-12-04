#include "editorial.h"
#include <stdlib.h>
#ifdef _WIN32
#include <windows.h>
#endif

int main(void)
{
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    Database db = {0};
    int ok = load_database(&db);
    if (ok)
        ok = run_menu(&db);
    else
        fputs("Не удалось прочитать базу articles.txt. Проверьте файл.\n", stderr);
    free(db.items);
    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
