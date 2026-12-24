#include <stdio.h>
#include "../include/List.h"

typedef struct {
    char name[16];
    int params;
    int arch;
    double size_gb;
} Model;

void print_int(const void *item) {
    const int *var = item;
    printf("%d", *var);
}

void print_model(const void *item) {
    const Model *m = item;
    printf("{%s, %dB, arch=%d, %.1fGB}", m->name, m->params, m->arch, m->size_gb);
}

void test_model_list(void);
void test_int_list(void);

int main(void) {
    test_int_list();
    test_model_list();

    return 0;
}

void test_int_list(void) {
    printf("\n---Int List---\n");
    List int_list;

    if (init_list(&int_list, sizeof(int), 8) == NULL) return;

    printf("Int list capacity: %zu\n", int_list.capacity);
    printf("Int list count: %zu\n", int_list.count);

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

    printf("Print the list\n");
    print_list(&int_list, print_int);

    free_list(&int_list);
}

void test_model_list(void) {
    printf("\n---Model List---\n");
    List model_list;

    if (init_list(&model_list, sizeof(Model), 0) == NULL) return;
    printf("Model list capacity: %zu\n", model_list.capacity);
    printf("Model list count: %zu\n", model_list.count);

    printf("Add 6 models into model list\n");
    Model models[6] = {
        {"gemma", 4, 1, 2.5},
        {"qwen", 7, 2, 4.7},
        {"llama", 8, 1, 4.9},
        {"mistral", 7, 1, 4.4},
        {"phi", 3, 2, 2.2},
        {"deepseek", 14, 3, 8.9}
    };
    for (size_t i = 0; i < 6; i++) {
        add_list(&model_list, &models[i]);
    }
    print_list(&model_list, print_model);

    printf("Insert models at front, index 3, and end\n");
    Model front_model = {"tiny", 1, 0, 0.6};
    Model mid_model = {"kda", 2, 4, 1.3};
    Model end_model = {"ultra", 70, 3, 42.0};
    insert_list(&model_list, &front_model, 0);
    insert_list(&model_list, &mid_model, 3);
    insert_list(&model_list, &end_model, model_list.count);
    print_list(&model_list, print_model);

    printf("Update index 1 and edit index 0 in place\n");
    Model updated = {"gemma3", 12, 1, 7.2};
    update_list(&model_list, &updated, 1);
    Model *first = get_list(&model_list, 0);
    first->params = 2;
    first->size_gb = 1.1;
    print_list(&model_list, print_model);

    printf("Obtain index 3 from model list\n");
    Model *got = get_list(&model_list, 3);
    print_model(got);
    printf("\n");

    printf("Delete front, index 2, and back\n");
    delete_list(&model_list, 0);
    delete_list(&model_list, 2);
    delete_list(&model_list, model_list.count - 1);
    print_list(&model_list, print_model);

    printf("Delete until it shrinks back to min capacity\n");
    while (model_list.count > 2) {
        delete_list(&model_list, 0);
    }
    print_list(&model_list, print_model);

    free_list(&model_list);
}
