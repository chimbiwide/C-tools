#include <string.h>
#include <stdio.h>
#include "../include/List.h"

List *init_list(List *list, const size_t type_size, const size_t init_capacity) {
    if (list == NULL || type_size == 0) return NULL;
    size_t capacity = init_capacity;
    if (capacity < MIN_CAPACITY) capacity = MIN_CAPACITY;
    list->elements = malloc(type_size * capacity);
    if (list->elements == NULL) return NULL;

    list->elem_size = type_size;
    list->count = 0;
    list->capacity = capacity;

    return list;
}

int add_list(List *list, const void *item) {
    if (list->count == list->capacity) {
        void *temp = realloc(list->elements, list->elem_size * list->capacity * 2);
        if (temp == NULL) return 1;
        list->elements = temp;
        list->capacity = list->capacity * 2;
    }

    unsigned char *array = list->elements;
    unsigned char *dest = array + (list->elem_size * list->count);
    memcpy(dest, item, list->elem_size);
    list->count++;
    return 0;
}

int insert_list(List *list, const void *item, const size_t pos) {
    if (pos > list->count) return 1;

    if (list->count == list->capacity) {
        void *temp = realloc(list->elements, list->elem_size * list->capacity * 2);
        if (temp == NULL) return 1;
        list->elements = temp;
        list->capacity = list->capacity * 2;
    }

    unsigned char *array = list->elements;
    unsigned char *dest = array + (list->elem_size * pos);
    unsigned char *end = array + (list->elem_size * list->count);
    // if not inserting at the end, shift elements
    if (dest != end) {
        unsigned char *offset = dest + list->elem_size;
        memmove(offset, dest, (size_t)(end-dest));
    }
    memcpy(dest, item, list->elem_size);
    list->count++;
    return 0;
}

int update_list(List *list, const void *item, const size_t pos) {
    if (pos >= list->count) return 1;

    unsigned char *array = list->elements;
    unsigned char *dest = array + (list->elem_size * pos);
    memcpy(dest, item, list->elem_size);
    return 0;
}

int delete_list(List *list, const size_t pos) {
    // access out of bounds
    if (pos >= list->count) return 1;

    unsigned char *array = list->elements;
    unsigned char *dest = array + (list->elem_size * pos);

    // element at the end
    if (pos == list->count - 1) {
        memset(dest, 0, list->elem_size);
        list->count--;
    }
    // element not at the end
    else {
        unsigned char *offset = dest + list->elem_size;
        unsigned char *end = array + list->elem_size * list->count;
        memmove(dest, offset, (size_t)(end-offset));
        list->count--;
    }

    if (list->count <= list->capacity / 4 && (list->capacity / 2) >= MIN_CAPACITY) {
        size_t new_capacity = list->capacity / 2;
        void *temp = realloc(list->elements, list->elem_size * new_capacity);
        if (temp != NULL) {
            list->elements = temp;
            list->capacity = new_capacity;
        }
    }
    return 0;
}

void *get_list(List *list, const size_t pos) {
    if (pos >= list->count) return NULL;
    unsigned char *array = list->elements;
    unsigned char *dest = array + (list->elem_size * pos);
    return dest;
}

void print_list(const List *list, PrintFn print_elem) {
    const unsigned char *array = list->elements;
    printf("[ ");
    for (size_t i = 0; i < list->count; i++) {
        const unsigned char *element = array + (i * list->elem_size);
        print_elem(element);
        if (i + 1 < list->count) printf(", ");
    }
    printf(" ]   ");
    printf("{ %zu elements and %zu capacity}\n", list->count, list->capacity);
}

void free_list(List *list) {
    free(list->elements);
    list->elements = NULL;
    list->elem_size = 0;
    list->count = 0;
    list->capacity = 0;
}
