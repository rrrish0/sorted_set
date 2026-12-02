#include "sorted_set.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static void print_set(const char *title, const IntSet *s) {
    printf("%s (size %d): { ", title, set_count(s));
    for (int i = 0; i < set_count(s); i++) {
        int val = 0;
        if (set_get(s, i, &val) == 0) {
            printf("%d ", val);
        }
    }
    printf("}\n");
}

int main(void) {
    IntSet a, b, res;
    set_init(&a, 2);
    set_init(&b, 2);
    set_init(&res, 2);

    printf("=== 1. Edge cases: empty set ===\n");
    int tmp = 0;
    printf("Has 10 in empty: %d (expected 0)\n", set_has(&a, 10));
    printf("Remove 10 from empty: code %d (expected 2)\n", set_remove(&a, 10));
    printf("Get index 0 in empty: code %d (expected 3)\n", set_get(&a, 0, &tmp));

    printf("\n=== 2. Single element and double remove ===\n");
    int was_there = 0;
    set_add(&a, 42, &was_there);
    print_set("Added 42", &a);
    printf("Remove 42 first time: code %d\n", set_remove(&a, 42));
    printf("Remove 42 second time: code %d (expected 2)\n", set_remove(&a, 42));

    printf("\n=== 3. Order, duplicates and out of bounds ===\n");
    set_add(&a, 30, &was_there);
    set_add(&a, 10, &was_there);
    set_add(&a, 20, &was_there);
    printf("Add 20 first time: was_there = %d (expected 0)\n", was_there);

    set_add(&a, 20, &was_there);
    printf("Add 20 second time: was_there = %d (expected 1)\n", was_there);
    print_set("Set A", &a);

    printf("Get index -1: code %d (expected 3)\n", set_get(&a, -1, &tmp));
    printf("Get index 10: code %d (expected 3)\n", set_get(&a, 10, &tmp));

    printf("\n=== 4. Set operations (merge) ===\n");
    set_add(&a, 40, NULL);

    set_add(&b, 30, NULL);
    set_add(&b, 40, NULL);
    set_add(&b, 50, NULL);
    set_add(&b, 60, NULL);

    print_set("A", &a);
    print_set("B", &b);

    set_union(&a, &b, &res);
    print_set("Union (A U B)", &res);

    set_intersect(&a, &b, &res);
    print_set("Intersect (A & B)", &res);

    set_diff(&a, &b, &res);
    print_set("Diff (A \\ B)", &res);

    printf("\n=== 5. Benchmark 10 000 elements ===\n");
    IntSet s_rand, s_asc;
    set_init(&s_rand, 16);
    set_init(&s_asc, 16);

    srand(42);
    clock_t t1 = clock();
    for (int i = 0; i < 10000; i++) {
        set_add(&s_rand, rand(), NULL);
    }
    clock_t t2 = clock();

    clock_t t3 = clock();
    for (int i = 0; i < 10000; i++) {
        set_add(&s_asc, i, NULL);
    }
    clock_t t4 = clock();

    double time_rand = (double)(t2 - t1) / CLOCKS_PER_SEC * 1000.0;
    double time_asc = (double)(t4 - t3) / CLOCKS_PER_SEC * 1000.0;

    printf("10 000 random:    %.3f ms (elements: %d)\n", time_rand, set_count(&s_rand));
    printf("10 000 ascending: %.3f ms (elements: %d)\n", time_asc, set_count(&s_asc));

    set_free(&a);
    set_free(&b);
    set_free(&res);
    set_free(&s_rand);
    set_free(&s_asc);

    return 0;
}
