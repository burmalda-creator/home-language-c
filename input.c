#include "editorial.h"
#include <ctype.h>
#include <errno.h>
#include <inttypes.h>
#include <stdint.h>
#include <string.h>

int read_line(FILE *stream, char *out, size_t size)
{
    size_t used = 0;
    int ch, invalid = 0;
    while ((ch = fgetc(stream)) != EOF && ch != '\n') {
        if (ch == '\0' || used == size - 1)
            invalid = 1;
        else
            out[used++] = (char)ch;
    }
    if (invalid || ferror(stream))
        return -1;
    if (ch == EOF && used == 0)
        return 0;
    while (used && isspace((unsigned char)out[used - 1]))
        used--;
    out[used] = '\0';
    size_t first = 0;
    while (first < used && isspace((unsigned char)out[first]))
        first++;
    memmove(out, out + first, used - first + 1);
    return 1;
}

int ask_text(const char *prompt, char *out, int allow_empty)
{
    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        int status = read_line(stdin, out, FIELD_SIZE);
        if (!status || ferror(stdin))
            return 0;
        if (status == 1 && (allow_empty || out[0]))
            return 1;
        puts("Проверьте ввод. Длина поля — до 255 байт.");
    }
}

int ask_number(const char *prompt, size_t low, size_t high, size_t *out)
{
    char line[FIELD_SIZE];
    while (ask_text(prompt, line, 0)) {
        char *end;
        errno = 0;
        uintmax_t value = strtoumax(line, &end, 10);
        if (isdigit((unsigned char)line[0]) && *end == '\0' && !errno
            && value >= low && value <= high) {
            *out = (size_t)value;
            return 1;
        }
        printf("Введите целое число от %zu до %zu.\n", low, high);
    }
    return 0;
}
