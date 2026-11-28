#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "glintstone.h"

typedef struct test_t
{
    int a;
    int b;
    int c;
    char *d;
} test_t;

int main()
{
    glintstone_schema_t *schema1 = glintstone_cast_schema("$int $int $int $string");

    int a = 10;
    int b = 20;
    int c = 30;
    char *d = "Truffade Z-Type";

    glintstone_store(schema1, &a, &b, &c, d);

    int e = 100;
    int f = 200;
    int g = 300;
    char *h = "Pegassi Tezract";

    glintstone_store(schema1, &e, &f, &g, h);

    int i = 1000;
    int j = 2000;
    int k = 3000;
    char *l = "Principe Deveste Eight";

    glintstone_store(schema1, &i, &j, &k, l);

    glintstone_record_t *current = schema1->head;

    while (current)
    {
        test_t t;
        glintstone_consume(schema1->schema_pattern, current->record, &t);
        printf("%d %d %d %s\n", t.a, t.b, t.c, t.d);
        current = current->next;
    }

    glintstone_clean(schema1);
}