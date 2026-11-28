#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct template_t
{
    int a;
    char b;
    int c;
} template_t;

typedef struct life_alloy_t
{
    int a;
    int b;
    char c;
    int d;
    char *e;
} life_alloy_t;

typedef struct miracle_matter_t
{
    int a;
    int b;
    char *c;
} miracle_matter_t;

// So int must start at a factor of 4
// Pointers and double must start at a factor of 8
// Char is the literal definition of freedom

// RESEARCH AND DEVELOPMENT DIVISION
// New features are researched and experimented upon here

int next_n_mult(int prev, int n)
{
    int next = ((prev / n) + 1) * n;

    return next;
}

void calculate_offsets(char *pattern, char *record, void *ptr)
{
    size_t len = strlen(pattern);

    unsigned int ptr_offset_total = 0;
    unsigned int record_offset_total = 0;

    for (unsigned int i = 0; i < len; i++)
    {
        char pole = *(pattern + i);
        printf("(%c) ", pole);

        if (pole == 'i')
        {
            bool check = (ptr_offset_total % 4 == 0);

            int num = *((int *)(record + record_offset_total));

            if (check)
            {
                memcpy((char *)ptr + ptr_offset_total, (char *)&num, sizeof(int));
            }
            else
            {
                int pre_offset = next_n_mult(ptr_offset_total, 4);
                memcpy((char *)ptr + pre_offset, (char *)&num, sizeof(int));
            }

            ptr_offset_total += 4;
            record_offset_total += 4;
        }
        else if (pole == 'c')
        {
            memcpy((char *)ptr + ptr_offset_total, (char *)record + record_offset_total, sizeof(char));
            ptr_offset_total += 1;
            record_offset_total += 1;
        }
        else if (pole == 's')
        {
            bool check = (ptr_offset_total % 8 == 0);

            char *tezeract = record + record_offset_total;
            if (check)
            {
                *((char **)((char *)ptr + ptr_offset_total)) = (char *)malloc(sizeof(char) + (strlen(tezeract) + 1));
                memcpy(*((char **)((char *)ptr + ptr_offset_total)), tezeract, strlen(tezeract) + 1);
            }
            else
            {
                int pre_offset = next_n_mult(ptr_offset_total, 8);
                *((char **)((char *)ptr + pre_offset)) = (char *)malloc(sizeof(char) + (strlen(tezeract) + 1));
                memcpy(*((char **)((char *)ptr + pre_offset)), tezeract, strlen(tezeract) + 1);
            }

            ptr_offset_total += 8;
            record_offset_total += strlen(record + record_offset_total) + 1;
        }
        else if (pole == 'd')
        {
            bool check = (ptr_offset_total % 8 == 0);

            if (check)
            {
            }
            else
            {
                int pre_offset = next_n_mult(ptr_offset_total, 8);
            }

            ptr_offset_total += 8;
        }

        printf("\n");
    }
}

int main()
{
    template_t t1 = {
        .a = 10,
        .b = 'a',
        .c = 20,
    };

    life_alloy_t la1 = {
        .a = 1,
        .b = 2,
        .c = 'z',
        .d = 4,
        .e = "Pegassi Zentorno",
    };

    printf("%d %d %c %d %s\n", la1.a, la1.b, la1.c, la1.d, la1.e);

    char *life_alloy = (char *)malloc(sizeof(char) * 30);
    memcpy(life_alloy, (char *)&(int){100}, sizeof(int));
    memcpy(life_alloy + 4, (char *)&(int){200}, sizeof(int));
    memcpy(life_alloy + 8, (char *)&(char){'x'}, sizeof(char));
    memcpy(life_alloy + 9, (char *)&(int){400}, sizeof(int));
    memcpy(life_alloy + 13, "Pegassi Tezeract", strlen("Pegassi Tezeract") + 1);

    calculate_offsets("iicis", life_alloy, &la1);

    printf("%d %d %c %d %s\n", la1.a, la1.b, la1.c, la1.d, la1.e);

    // ANOTHER PART

    char buff[64] = {0};
    char *pattern = "Shout;out;to;my;brothers;from;the;block";
    unsigned int error_check = 0;

    // It also copies the delimiter
    void *located = _memccpy(buff, pattern, ';', strlen(pattern) + 1);

    if (!located)
    {
        printf("Delimiter not located\n");
        error_check++;
        located = _memccpy(buff, pattern, 0, strlen(pattern) + 1);
    }

    printf("%c %c\n", *((char *)located), *(buff + 5));
    printf("%p %p\n", located, buff + 6);

    ptrdiff_t diff = (char *)located - (char *)buff;

    // Hacko; (6)
    size_t buff_len = strlen(buff);
    char *reloc = (char *)malloc((buff_len) * sizeof(char));
    memcpy(reloc, buff, sizeof(char) * (buff_len - 1));
    *(reloc + buff_len - 1) = 0;

    printf("%ld %ld\n", (long)strlen(pattern), (long)diff);

    pattern += error_check + diff;

    if (!*pattern)
    {
        printf("Somehow this fucking magic shit works\n");
    }

    printf("%ld %ld\n", (long)strlen(pattern), (long)diff);

    printf("%s\n", pattern);
    printf("Carian slicer: %s", reloc);

    return 0;
}