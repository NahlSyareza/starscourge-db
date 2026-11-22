#include <stdio.h>

typedef struct glintstone_record_t
{
    struct glintstone_record_t *next;
    char *record;
} glintstone_record_t;

typedef struct glintstone_schema_t
{
    char *schema_pattern;
    unsigned int size;
    glintstone_record_t *head;
    glintstone_record_t *tail;
} glintstone_schema_t;

// void glintstone_consume(char *dest, void *generic, unsigned int *start_index, char *pattern);
// char *glintstone_store(char *patterns, ...);
void glintstone_store(glintstone_schema_t *schema, ...);
glintstone_schema_t *glintstone_cast_schema(char *pattern);