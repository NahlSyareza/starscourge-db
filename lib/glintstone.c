#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include "glintstone.h"
#include "auxlib.h"

// typedef struct glintstone_n
// {
//     struct glintstone_n *next;
//     void *item;
// } glintstone_n;

// typedef struct glintstone_ll
// {
//     glintstone_n *head;
//     glintstone_n *tail;
//     size_t size;
// } glintstone_ll;

// glintstone_ll *create_glintstone_ll()
// {
//     glintstone_ll *ll = (glintstone_ll *)malloc(sizeof(glintstone_ll));
//     ll->head = NULL;
//     ll->tail = NULL;
//     ll->size = 0;

//     return ll;
// }

typedef struct glintstone_pebble_t
{
    size_t length;
    void *item;
} glintstone_pebble_t;

// Massive pointer freeing issue here
// void push_glintstone_ll(glintstone_ll *ll, void *item)
// {
//     glintstone_n *n = (glintstone_n *)malloc(sizeof(glintstone_n));
//     n->next = NULL;
//     n->item = item;

//     if (!ll->size)
//     {
//         ll->head = n;
//         ll->tail = n;
//     }
//     else
//     {
//         ll->tail->next = n;
//         ll->tail = n;
//     }

//     ll->size++;
// }

/**
 * See the input and outputs it's length
 * $int = 4 bytes
 * $string = until a null-terminator is found
 */
size_t glintstone_comparator(char *input, void *generic)
{
    if (!strcmp(input, "$int"))
    {
        return 4;
    }
    else if (!strcmp(input, "$string"))
    {
        return strlen((char *)generic) + 1;
    }
    else if (!strcmp(input, "$double"))
    {
        return 8;
    }

    return 0;
}

void cuckoo_glintstone(char *dest, char *generic, unsigned int *start_index, size_t len)
{
    for (int i = 0; i < (int)len; i++)
    {
        dest[*start_index + i] = *((char *)(generic + i));
    }

    *start_index += len;
}

/**
 * Retrieves the pattern from a string
 * "$int $string $int" => "$int" "$string" "$int"
 */
char *glintstone_slicer(char **input)
{
    size_t len = strlen(*input);
    size_t internal_offset = 0;
    char buff[64] = {0};

    for (int i = 0; i < (int)len; i++)
    {
        if (*(*input + i) == ' ')
        {
            break;
        }

        // glintstone_append(buff, *(*input + i));
        strncat(buff, *input + i, 1);
        internal_offset++;
    }

    if (internal_offset < len)
    {
        *input = *input + internal_offset + 1;
    }
    else
    {
        *input = *input + internal_offset;
    }

    char *r = (char *)malloc(sizeof(char) * (internal_offset + 1));
    strcpy(r, buff);
    r[internal_offset] = '\0';

    return r;
}

glintstone_schema_t *glintstone_cast_schema(char *pattern)
{
    glintstone_schema_t *schema = (glintstone_schema_t *)malloc(sizeof(glintstone_schema_t));

    size_t len = strlen(pattern);
    schema->schema_pattern = (char *)malloc(sizeof(char) * (len + 1));
    strcpy(schema->schema_pattern, pattern);
    schema->schema_pattern[len] = '\0';

    schema->head = NULL;
    schema->tail = NULL;

    schema->size = 0;

    return schema;
}

glintstone_record_t *glintstone_cast_record(char *record)
{
    glintstone_record_t *carian = (glintstone_record_t *)malloc(sizeof(glintstone_record_t));
    carian->record = record;

    carian->next = NULL;

    return carian;
}

void glintstone_insertion(glintstone_schema_t *schema, glintstone_record_t *record)
{
    printf("%d\n", schema->size);

    if (!schema->size)
    {
        schema->head = record;
        schema->tail = record;
    }
    else
    {
        schema->tail->next = record;
        schema->tail = record;
    }

    schema->size++;
}

/**
 * Real magic shit right here, but nah mostly it's for storing stuff
 */
void glintstone_store(glintstone_schema_t *schema, ...)
{
    va_list args;
    va_start(args, schema);

    size_t pattern_len = strlen(schema->schema_pattern);
    char *copy = (char *)malloc(sizeof(char) * (pattern_len + 1));
    char *copy_ptr = copy;

    strcpy(copy, schema->schema_pattern);
    copy[pattern_len] = '\0';

    size_t final_length = 0;

    char pattern[16] = {1, 0};

    // glintstone_ll *ll = create_glintstone_ll();
    linked_list_t *ll = auxl_create_linked_list();

    while (*pattern)
    {
        char *c = glintstone_slicer(&copy);

        memset(pattern, 0, 16);

        strcpy(pattern, c);

        free(c);

        c = NULL;

        if (!strcmp(pattern, "$int"))
        {
            int *value = va_arg(args, int *);
            size_t value_length = glintstone_comparator(pattern, NULL);
            final_length += value_length;
            glintstone_pebble_t *pebble = (glintstone_pebble_t *)malloc(sizeof(glintstone_pebble_t));
            pebble->item = value;
            pebble->length = value_length;
            auxl_insert_linked_list(ll, pebble);
        }
        else if (!strcmp(pattern, "$string"))
        {
            char *value = va_arg(args, char *);
            size_t value_length = glintstone_comparator(pattern, value);
            final_length += value_length;
            glintstone_pebble_t *pebble = (glintstone_pebble_t *)malloc(sizeof(glintstone_pebble_t));
            pebble->item = value;
            pebble->length = value_length;
            auxl_insert_linked_list(ll, pebble);
        }
    }

    printf("Final length: %lu\n", final_length);

    char *storage = (char *)calloc(final_length, sizeof(char));

    unsigned int index = 0;

    node_t *current = ll->head;

    while (current)
    {
        glintstone_pebble_t *pebble = (glintstone_pebble_t *)current->ptr;
        cuckoo_glintstone(storage, pebble->item, &index, pebble->length);
        free(pebble);
        current = current->next;
    }

    free(copy_ptr);

    glintstone_record_t *record = glintstone_cast_record(storage);

    glintstone_insertion(schema, record);

    auxl_clean_linked_list(ll);
}

void glintstone_clean(glintstone_schema_t *schema)
{
    glintstone_record_t *current = schema->head;

    while (current)
    {
        glintstone_record_t *to_free = current;
        free(current->record);
        current = current->next;
        free(to_free);
    }

    free(schema->schema_pattern);
    free(schema);
}
