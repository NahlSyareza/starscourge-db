#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include "glintstone.h"
#include "auxlib.h"

typedef struct glintstone_pebble_t
{
    size_t length;
    void *item;
} glintstone_pebble_t;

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
        dest[*start_index + i] = *((generic + i));
    }

    *start_index += len;
}

/**
 * Retrieves the pattern from a string
 * "$int $string $int" => "$int" "$string" "$int"
 */
char *glintstone_slicer(char **input)
{
    char buff[16] = {0};

    // Copied "$int " (6)
    // Suppose "$string", no delimiter found, go to the if statement
    void *delimiter_loc = _memccpy(buff, *input, ' ', strlen(*input) + 1);
    unsigned int error_check = 0;

    if (!delimiter_loc)
    {
        error_check++;
        delimiter_loc = _memccpy(buff, *input, 0, strlen(*input) + 1);
    }

    // strlen "$int " is 5
    // Case no delimiter found: strlen "$string" is 7
    size_t buff_len = strlen(buff);

    // Case of no delimiter found, this is pizdec
    char *carian_slicer = (char *)malloc(sizeof(char) * (strlen(buff) + error_check));
    memcpy(carian_slicer, buff, buff_len - 1 + error_check);
    *(carian_slicer + buff_len - 1 + error_check) = 0;

    // Advance "$int $string", $string starts at index 5. Same as strlen "$int "
    // Suppose "$string". Len is 7, need to go to 8
    *input += buff_len;

    return carian_slicer;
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

int cuckoo_next_mult(int prev, int n)
{
    int next = ((prev / n) + 1) * n;

    return next;
}

// Fix the pattern type shit.
// Still uses the old pattern of 'i' or 'c' or 's' instead of the '$int' '$string'
void glintstone_consume(char *pattern, char *record, void *ptr)
{
    size_t len = strlen(pattern);

    unsigned int ptr_offset_total = 0;
    unsigned int record_offset_total = 0;

    char *internal_pattern = (char *)malloc(sizeof(char) + (strlen(pattern) + 1));
    char *tracker = internal_pattern;
    memcpy(internal_pattern, pattern, sizeof(char) * (strlen(pattern) + 1));

    while (*internal_pattern)
    {
        char *carian = glintstone_slicer(&internal_pattern);

        printf("%s:", carian);

        if (!strcmp("$int", carian))
        {
            bool check = (ptr_offset_total % 4 == 0);

            int num = *((int *)(record + record_offset_total));

            printf(" %d", num);

            if (check)
            {
                memcpy((char *)ptr + ptr_offset_total, (char *)&num, sizeof(int));
            }
            else
            {
                int pre_offset = cuckoo_next_mult(ptr_offset_total, 4);
                memcpy((char *)ptr + pre_offset, (char *)&num, sizeof(int));
            }

            ptr_offset_total += 4;
            record_offset_total += 4;
        }
        else if (!strcmp("$char", carian))
        {
            printf(" %c", *((char *)record + record_offset_total));
            memcpy((char *)ptr + ptr_offset_total, (char *)record + record_offset_total, sizeof(char));
            ptr_offset_total += 1;
            record_offset_total += 1;
        }
        else if (!strcmp("$string", carian))
        {
            bool check = (ptr_offset_total % 8 == 0);

            // printf(" (%d) ", record_offset_total);

            char *tezeract = record + record_offset_total;

            printf(" %s", tezeract);
            if (check)
            {
                *((char **)((char *)ptr + ptr_offset_total)) = (char *)malloc(sizeof(char) + (strlen(tezeract) + 1));
                memcpy(*((char **)((char *)ptr + ptr_offset_total)), tezeract, strlen(tezeract) + 1);
            }
            else
            {
                int pre_offset = cuckoo_next_mult(ptr_offset_total, 8);
                *((char **)((char *)ptr + pre_offset)) = (char *)malloc(sizeof(char) + (strlen(tezeract) + 1));
                memcpy(*((char **)((char *)ptr + pre_offset)), tezeract, strlen(tezeract) + 1);
            }

            ptr_offset_total += 8;
            record_offset_total += strlen(record + record_offset_total) + 1;
        }
        else if (!strcmp("$double", carian))
        {
            bool check = (ptr_offset_total % 8 == 0);

            if (check)
            {
            }
            else
            {
                int pre_offset = cuckoo_next_mult(ptr_offset_total, 8);
            }

            ptr_offset_total += 8;
        }

        printf("\n");

        free(carian);
        carian = NULL;
    }

    return;

    free(tracker);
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
