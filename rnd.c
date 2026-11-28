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

int main()
{
    char caster[4] = {0};
    int a = 40;

    memcpy(caster, (char *)&a, sizeof(int));

    printf("%d\n", *(int *)caster);
}