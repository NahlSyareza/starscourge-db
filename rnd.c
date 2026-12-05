#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// int always on a multiple of 4
// char can be anywhere
// pointers and doubles must be a multiple of 8

typedef struct complex_t {
    int a;
    char b;
    char* c;
    int d;
    char e;
    int f;
} complex_t;

char *string_splitter(char **pattern, char delimiter) {
    size_t pattern_len = strlen(*pattern);

    char *buff = calloc(pattern_len + 1, sizeof(char));

    void *loc = _memccpy(buff, *pattern, delimiter, pattern_len + 1);

    char *retval = *pattern;

    // $int 0
    size_t buff_len = strlen(buff);

    if (loc) {
        // retval = *pattern;
        *(*pattern + buff_len - 1) = 0;
        *pattern += buff_len;
    } else {
        // printf("loc is %p\n", loc);
        // retval = *pattern;
        *pattern += buff_len;
    }

    return retval;
}

int next_mult(int prev, int n) {
    int next = ((prev / n) + 1) * n;

    return next;
}

void print_struct(char** schema, void* strct) {
    int total_offset = 0;

    if (!strct) {
        printf("HEY, strct is NULL mfker");
        return;
    }

    while (**schema) {
        char* split_bef = string_splitter(schema, ' ');

        printf("%s\n", split_bef);

        if (!strcmp("$int", split_bef)) {
            int valid_offset = total_offset % 4 == 0 ? total_offset : next_mult(total_offset, 4);

            // total_offset = !total_offset ? 4 : valid_offset;
            total_offset = valid_offset + 4;

            // printf("$int valid offset: %d\n", valid_offset);
            printf("Value: %d\n", *(int*)((char*)strct + valid_offset));
        } else if (!strcmp("$string", split_bef)) {
            int valid_offset = total_offset % 4 == 0 ? total_offset : next_mult(total_offset, 8);

            total_offset = valid_offset + 8;

            // printf("string valid offset: %d\n", valid_offset);
            printf("Value: %s\n", *(char**)((char*)strct + valid_offset));
        } else if (!strcmp("$char", split_bef)) {
            // printf("$char valid offset: %d\n", total_offset);
            printf("Value: %c\n", *(char*)((char*)strct + total_offset));
            total_offset += 1;
        }
    }
}

int main() {
    complex_t c1 = {
        .a = 1,
        .b = 'a',
        .c = "Pegassi",
        .d = 2,
        .e = 'b',
        .f = 3,
    };

    char* schema = "$int $char $string $int $char $int";
    print_struct(&schema, &c1);
}