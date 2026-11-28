#include <stdio.h>
#include <stdbool.h>

#ifndef AUXLIB_H
#define AUXLIB_H

// #define AUXLIB_API
#if defined(_WIN32)
// #if defined(AUXLIB_EXPORTS)
//     #define AUXLIB_API __declspec(dllexport)
// # else
#define AUXLIB_API __declspec(dllexport)
// #endif
#else
#define AUXLIB_API AUXLIB_API __attribute__((visibility("default")))
#endif

typedef struct array_t
{
    int arr_size;
    size_t data_size;
    void *arr;
} array_t;

typedef struct node_t
{
    struct node_t *next;
    void *ptr;
} node_t;

typedef struct linked_list_t
{
    node_t *head;
    node_t *tail;
    bool is_single;
    int size;
} linked_list_t;

AUXLIB_API void init();
AUXLIB_API void auxl_swap(void *one, void *two, size_t size);
AUXLIB_API array_t *auxl_create_array(int arr_size, void *arr, size_t data_size);
AUXLIB_API void auxl_clean_array(array_t *array);
AUXLIB_API linked_list_t *auxl_create_linked_list();
AUXLIB_API void auxl_insert_linked_list(linked_list_t *linked_list, void *ptr);
AUXLIB_API void auxl_clean_linked_list(linked_list_t *linked_list);
AUXLIB_API void merge_sort(int *arr, int left, int right);

#endif