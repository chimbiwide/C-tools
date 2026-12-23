#include <stdio.h>
#include "../include/List.h"

typedef struct {
    int params;
    int arch;
} Model;

int main(void) {
    List int_list;
    List model_list;

    if (init_list(&int_list, sizeof(int), 8) == NULL) return 1;
    if (init_list(&model_list, sizeof(Model), 0) == NULL) return 1;

    printf("Int list capacity: %zu\n", int_list.capacity);
    printf("Int list count: %zu\n", int_list.count);
    printf("Model list capacity: %zu\n", model_list.capacity);
    printf("Model list count: %zu\n", model_list.count);

    printf("Insert 1000 items into int list\n");
    for (int i = 0; i < 1000; i++) {
        add_list(&int_list, &i);
    }
    printf("Int list capacity: %zu\n", int_list.capacity);
    printf("Int list count: %zu\n", int_list.count);

    printf("Delete some shit\n");
    delete_list(&int_list, 999);
    delete_list(&int_list, 467);
    delete_list(&int_list, 0);
    printf("Int list capacity: %zu\n", int_list.capacity);
    printf("Int list count: %zu\n", int_list.count);

    printf("Obtain data from the int list\n");
    printf("%d\n", *(int *)get_list(&int_list, 2));

    printf("Delete bunch of shit\n");
    for (int i = 0; i < 995; i++) {
        delete_list(&int_list, 0);
    }
    printf("Int list capacity: %zu\n", int_list.capacity);
    printf("Int list count: %zu\n", int_list.count);
    printf("Obtain data from the int list\n");
    printf("%d\n", *(int *)get_list(&int_list, 0));

    free_list(&int_list);
    free_list(&model_list);


    return 0;
}
