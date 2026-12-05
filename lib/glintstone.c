#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include "glintstone.h"
#include "auxlib.h"

typedef struct glintstone_pebble_t {
    size_t length;
    void *itemv1;
    char* itemv2;
} glintstone_pebble_t;

/**
 * See the input and outputs it's length
 * $int = 4 bytes
 * $string = until a null-terminator is found, it also includes the null terminator
 * $double = 8 bytes
 * $char = 1 bytes (unimplemented)
 */
size_t glintstone_comparator(char *input, void *generic) {
    if (!strcmp(input, "$int")) {
        return 4;
    } else if (!strcmp(input, "$string")) {
        return strlen(generic) + 1;
    } else if (!strcmp(input, "$double")) {
        return 8;
    }

    return 0;
}


/**
 * Retrieves the pattern from a string
 * "$int $string $int" => "$int" "$string" "$int"
 */
char *glintstone_slicer(char **input) {
    size_t input_len = strlen(*input);

    char *buff = calloc(input_len + 1, sizeof(char));

    void *loc = _memccpy(buff, *input, ' ', input_len + 1);

    char *retval;

    size_t buff_len = strlen(buff);

    if (loc) {
        retval = *input;
        *(*input + buff_len - 1) = 0;
        *input += buff_len;
    } else {
        retval = *input;
        *input += buff_len;
    }

    return retval;
}

glintstone_schema_t *glintstone_cast_schema(char *pattern) {
    glintstone_schema_t *schema = (glintstone_schema_t *) malloc(sizeof(glintstone_schema_t));

    size_t len = strlen(pattern);
    schema->schema_pattern = (char *) malloc(sizeof(char) * (len + 1));
    strcpy(schema->schema_pattern, pattern);
    schema->schema_pattern[len] = '\0';

    schema->head = NULL;
    schema->tail = NULL;

    schema->size = 0;

    return schema;
}

glintstone_record_t *glintstone_cast_record(char *record) {
    glintstone_record_t *carian = (glintstone_record_t *) malloc(sizeof(glintstone_record_t));
    carian->record = record;

    carian->next = NULL;

    return carian;
}

void glintstone_insertion(glintstone_schema_t *schema, glintstone_record_t *record) {
    // printf("%d\n", schema->size);

    if (!schema->size) {
        schema->head = record;
        schema->tail = record;
    } else {
        schema->tail->next = record;
        schema->tail = record;
    }

    schema->size++;
}

void cuckoo_glintstone(char *dest, char *generic, unsigned int *start_index, size_t len) {
    memcpy(dest + *start_index, generic, len);

    *start_index += len;
}

/**
 * Real magic right here, but nah mostly it's for storing stuff
 */
void glintstone_store(glintstone_schema_t *schema, ...) {
    va_list args;
    va_start(args, schema);

    size_t pattern_len = strlen(schema->schema_pattern);
    char *pattern_copy = malloc(sizeof(char) * (pattern_len + 1));
    memcpy(pattern_copy, schema->schema_pattern, pattern_len + 1);
    // Used for freeing
    char *pattern_copy_start = pattern_copy;

    size_t final_length = 0;

    linked_list_t *ll = auxl_create_linked_list();

    while (*pattern_copy) {
        char *sliced_pattern = glintstone_slicer(&pattern_copy);

        void *generic_value = va_arg(args, void *);

        glintstone_pebble_t *pebble = malloc(sizeof(glintstone_pebble_t));
        size_t value_len = 0;

        if (!strcmp(sliced_pattern, "$int")) {
            int actual_value = *(int *) generic_value;
            value_len = glintstone_comparator(sliced_pattern, NULL);
            pebble->itemv2 = malloc(sizeof(int));
            memcpy(pebble->itemv2, (char*)&actual_value, sizeof(int));
        } else if (!strcmp(sliced_pattern, "$string")) {
            char *actual_value = *(char**)generic_value;
            value_len = glintstone_comparator(sliced_pattern, actual_value);
            pebble->itemv2 = malloc(sizeof(char) * value_len);
            memcpy(pebble->itemv2, actual_value, value_len);
        }

        if (!value_len) {
            printf("value_len is 0. It should NOT BE 0 mfker\n");
            exit(67);
        }

        final_length += value_len;

        // pebble->item = generic_value;
        pebble->length = value_len;

        auxl_insert_linked_list(ll, pebble);
    }

    // printf("Final length: %lu\n", final_length);

    char *storage = calloc(final_length, sizeof(char));

    unsigned int index = 0;

    node_t *current = ll->head;

    while (current) {
        glintstone_pebble_t *pebble = (glintstone_pebble_t *) current->ptr;
        cuckoo_glintstone(storage, pebble->itemv2, &index, pebble->length);
        free(pebble);
        current = current->next;
    }

    free(pattern_copy_start);

    glintstone_record_t *record = glintstone_cast_record(storage);

    glintstone_insertion(schema, record);

    auxl_clean_linked_list(ll);
}

int cuckoo_next_mult(int prev, int n) {
    int next = ((prev / n) + 1) * n;

    return next;
}

// Fix the pattern type shit.
// Still uses the old pattern of 'i' or 'c' or 's' instead of the '$int' '$string'
/**
 *
 * @param pattern self-explanatory nilla
 * @param record the char* where the bytes are stored
 * @param ptr target struct
 */
void glintstone_consume(char *pattern, char *record, void *ptr) {
    size_t pattern_len = strlen(pattern);

    unsigned int ptr_offset_total = 0;
    unsigned int record_offset_total = 0;

    char *pattern_copy = malloc(sizeof(char) + (pattern_len + 1));
    // Again, used for freeing
    char *pattern_copy_start = pattern_copy;
    memcpy(pattern_copy, pattern, sizeof(char) * (pattern_len + 1));

    while (*pattern_copy) {
        char *pattern_sliced = glintstone_slicer(&pattern_copy);

        if (!strcmp("$int", pattern_sliced)) {
            int mod = ptr_offset_total % 4;
            bool check = (mod == 0);

            int num = *((int *) (record + record_offset_total));

            // printf(" %d", num);

            if (check) {
                memcpy((char *) ptr + ptr_offset_total, (char *) &num, sizeof(int));
            } else {
                int pre_offset = cuckoo_next_mult(ptr_offset_total, 4);
                memcpy((char *) ptr + pre_offset, (char *) &num, sizeof(int));
            }

            ptr_offset_total += 4 + mod;
            record_offset_total += 4;
        } else if (!strcmp("$char", pattern_sliced)) {
            // printf(" %c", *((char *)record + record_offset_total));
            memcpy((char *) ptr + ptr_offset_total, (char *) record + record_offset_total, sizeof(char));
            ptr_offset_total += 1;
            record_offset_total += 1;
        } else if (!strcmp("$string", pattern_sliced)) {
            int mod = ptr_offset_total % 8;
            bool check = (mod == 0);

            char *tezeract = record + record_offset_total;

            if (check) {
                *((char **) ((char *) ptr + ptr_offset_total)) = (char *) malloc(sizeof(char) + (strlen(tezeract) + 1));
                memcpy(*((char **) ((char *) ptr + ptr_offset_total)), tezeract, strlen(tezeract) + 1);
            } else {
                int pre_offset = cuckoo_next_mult(ptr_offset_total, 8);
                printf("Pre offset: %d\n", pre_offset);
                printf("Go here fool\n");
                *((char **) ((char *) ptr + pre_offset)) = (char *) malloc(sizeof(char) + (strlen(tezeract) + 1));
                memcpy(*((char **) ((char *) ptr + pre_offset)), tezeract, strlen(tezeract) + 1);
            }

            ptr_offset_total += 8 + mod;
            record_offset_total += strlen(record + record_offset_total) + 1;
        } else if (!strcmp("$double", pattern_sliced)) {
            bool check = (ptr_offset_total % 8 == 0);

            if (check) {
            } else {
                int pre_offset = cuckoo_next_mult(ptr_offset_total, 8);
            }

            ptr_offset_total += 8;
        }
    }



    free(pattern_copy_start);
}

void glintstone_clean(glintstone_schema_t *schema) {
    glintstone_record_t *current = schema->head;

    while (current) {
        glintstone_record_t *to_free = current;
        free(current->record);
        current = current->next;
        free(to_free);
    }

    free(schema->schema_pattern);
    free(schema);
}
