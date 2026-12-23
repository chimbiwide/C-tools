#ifndef LIST_H
#define LIST_H
#include <stdlib.h>

#define MIN_CAPACITY 4

typedef struct {
    void *elements;
    size_t elem_size;
    size_t count;
    size_t capacity;
} List;

List *init_list(List *list, const size_t type_size, const size_t init_capacity);
int add_list(List *list, const void *item);
// there should be an insert (at index) and update (at index)
int delete_list(List *list, size_t pos);
void *get_list(List *list, size_t pos);
void free_list(List *list);

#endif
