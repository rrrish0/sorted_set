#ifndef SORTED_SET_H
#define SORTED_SET_H

typedef struct {
    int *data;
    int size;
    int capacity;
} IntSet;

int set_init(IntSet *s, int start_capacity);
void set_free(IntSet *s);

int set_has(const IntSet *s, int x);
int set_add(IntSet *s, int x, int *was_there);
int set_remove(IntSet *s, int x);

int set_count(const IntSet *s);
int set_get(const IntSet *s, int index, int *res);

int set_union(const IntSet *a, const IntSet *b, IntSet *res);
int set_intersect(const IntSet *a, const IntSet *b, IntSet *res);
int set_diff(const IntSet *a, const IntSet *b, IntSet *res);

#endif
