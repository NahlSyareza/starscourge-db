#include <stdio.h>

#ifndef GLINTSTONE_H
#define GLINTSTONE_H

#if defined(_WIN32)
#define GLINTSTONE_API __declspec(dllexport)
#else
#define GLINTSTONE_API GLINSTONE_API __attribute__((visibility("default")))
#endif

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
GLINTSTONE_API void glintstone_store(glintstone_schema_t *schema, ...);
GLINTSTONE_API glintstone_schema_t *glintstone_cast_schema(char *pattern);
GLINTSTONE_API void glintstone_consume(char *pattern, char *record, void *ptr);
GLINTSTONE_API void glintstone_clean(glintstone_schema_t *schema);

#endif