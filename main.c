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

    glintstone_store(t1, &hc1.a, hc1.b, &hc1.c, hc1.d);


}