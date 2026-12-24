#include <stdio.h>
#include <string.h>
#include "../include/Arena.h"

typedef struct {
    char name[16];
    int age;
} Dude;

int main(void) {
    unsigned char array[256];
    Arena arena = {0};
    init_arena(&arena, array, sizeof(array));

    int *number;
    Dude *somedude;

    number = (int *)alloc_arena(&arena, sizeof(int));
    somedude = (Dude *)alloc_arena(&arena, sizeof(Dude));

    *number = 345986;
    memcpy(somedude->name, "DUDE", sizeof(somedude->name));
    somedude->age = 67;

    printf("%d\n", *number);
    printf("Dude's name: %s\n", somedude->name);
    printf("Dude's age: %d\n", somedude->age);
}
