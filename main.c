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
        int xa = *((int *)current->record);
        int xb = *((int *)(current->record + 4));
        int xc = *((int *)(current->record + 8));
        size_t xd_len = strlen(current->record + 12);
        char *xd = (char *)malloc(sizeof(char) * (xd_len + 1));
        strcpy(xd, current->record + 12);
        xd[xd_len] = '\0';
        printf("%d %d %d %s\n", xa, xb, xc, xd);
        glintstone_record_t *freedom = current;
        current = current->next;
        free(xd);
    }

    test_t test_try;

    glintstone_consume(schema1->schema_pattern, schema1->head->record, &test_try);

    printf("%d %d %d %s\n", test_try.a, test_try.b, test_try.c, test_try.d);

    glintstone_clean(schema1);
}