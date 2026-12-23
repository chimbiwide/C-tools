#ifndef LIST_H
#define LIST_H
#include <stdlib.h>

#define MIN_CAPACITY 4

typedef void (*PrintFn)(const void *item);

typedef struct {
    void *elements;
    size_t elem_size;
    size_t count;
    size_t capacity;
} List;

List *init_list(List *list, const size_t type_size, const size_t init_capacity);
int add_list(List *list, const void *item);
int insert_list(List *list, const void *item, const size_t pos);
int update_list(List *list, const void *item, const size_t pos);
int delete_list(List *list, const size_t pos);
void *get_list(List *list, const size_t pos);
void print_list(const List *list, PrintFn print_elem);
void free_list(List *list);

#endif
