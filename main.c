#include <stdio.h>
#include "glintstone.h"

typedef struct hardcore_t {
    int a;
    char* b;
    int c;
    char* d;
}hardcore_t;

int main()
{
    glintstone_schema_t* t1 = glintstone_cast_schema("$int $string $int $string");

    hardcore_t hc1 = {
        .a =  10,
        .b = "Pegassi Zorusso",
        .c = 100,
        .d = "Pegassi Reaper",
    };

    glintstone_store(t1, &hc1.a, &hc1.b, &hc1.c, &hc1.d);

    hardcore_t hc2;

    glintstone_consume(t1->schema_pattern, t1->head->record, &hc2);

    printf("A: \t%s\n", t1->head->record + 4);

    printf("B: \t\t%d %s %d %s\n", hc2.a, hc2.b, hc2.c, hc2.d);
}