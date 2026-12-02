#include "sorted_set.h"
#include <stdlib.h>

int set_init(IntSet *s, int start_capacity) {
    if (s == NULL) {
        return 1;
    }
    if (start_capacity <= 0) {
        start_capacity = 4;
    }

    s->size = 0;
    s->capacity = start_capacity;
    s->data = (int *)malloc(s->capacity * sizeof(int));

    if (s->data == NULL) {
        return 1;
    }
    return 0;
}

void set_free(IntSet *s) {
    if (s == NULL) {
        return;
    }
    free(s->data);
    s->data = NULL;
    s->size = 0;
    s->capacity = 0;
}

static int find_pos(const IntSet *s, int x, int *found) {
    int left = 0;
    int right = s->size;

    while (left < right) {
        int mid = left + (right - left) / 2;

        if (s->data[mid] == x) {
            *found = 1;
            return mid;
        }
        if (s->data[mid] < x) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }

    *found = 0;
    return left;
}

int set_has(const IntSet *s, int x) {
    if (s == NULL || s->size == 0) {
        return 0;
    }

    int found = 0;
    find_pos(s, x, &found);
    return found;
}

int set_add(IntSet *s, int x, int *was_there) {
    if (s == NULL) {
        return 1;
    }
    if (was_there != NULL) {
        *was_there = 0;
    }

    int found = 0;
    int pos = find_pos(s, x, &found);

    if (found == 1) {
        if (was_there != NULL) {
            *was_there = 1;
        }
        return 0;
    }

    if (s->size == s->capacity) {
        int new_capacity = s->capacity * 2;
        int *new_data = (int *)realloc(s->data, new_capacity * sizeof(int));
        if (new_data == NULL) {
            return 1;
        }
        s->data = new_data;
        s->capacity = new_capacity;
    }

    for (int i = s->size; i > pos; i--) {
        s->data[i] = s->data[i - 1];
    }

    s->data[pos] = x;
    s->size++;
    return 0;
}

int set_remove(IntSet *s, int x) {
    if (s == NULL) {
        return 1;
    }

    int found = 0;
    int pos = find_pos(s, x, &found);

    if (found == 0) {
        return 2;
    }

    for (int i = pos; i < s->size - 1; i++) {
        s->data[i] = s->data[i + 1];
    }

    s->size--;
    return 0;
}

int set_count(const IntSet *s) {
    if (s == NULL) {
        return 0;
    }
    return s->size;
}

int set_get(const IntSet *s, int index, int *res) {
    if (s == NULL || res == NULL) {
        return 1;
    }
    if (index < 0 || index >= s->size) {
        return 3;
    }

    *res = s->data[index];
    return 0;
}

static int prepare_res(IntSet *res, int need_capacity) {
    if (need_capacity > res->capacity) {
        int *new_data = (int *)realloc(res->data, need_capacity * sizeof(int));
        if (new_data == NULL) {
            return 1;
        }
        res->data = new_data;
        res->capacity = need_capacity;
    }
    res->size = 0;
    return 0;
}

int set_union(const IntSet *a, const IntSet *b, IntSet *res) {
    if (a == NULL || b == NULL || res == NULL) {
        return 1;
    }
    if (res == a || res == b) {
        return 1;
    }

    if (prepare_res(res, a->size + b->size) != 0) {
        return 1;
    }

    int i = 0, j = 0, k = 0;
    while (i < a->size && j < b->size) {
        if (a->data[i] < b->data[j]) {
            res->data[k++] = a->data[i++];
        } else if (a->data[i] > b->data[j]) {
            res->data[k++] = b->data[j++];
        } else {
            res->data[k++] = a->data[i++];
            j++;
        }
    }

    while (i < a->size) {
        res->data[k++] = a->data[i++];
    }
    while (j < b->size) {
        res->data[k++] = b->data[j++];
    }

    res->size = k;
    return 0;
}

int set_intersect(const IntSet *a, const IntSet *b, IntSet *res) {
    if (a == NULL || b == NULL || res == NULL) {
        return 1;
    }
    if (res == a || res == b) {
        return 1;
    }

    int min_size = (a->size < b->size) ? a->size : b->size;
    if (prepare_res(res, min_size) != 0) {
        return 1;
    }

    int i = 0, j = 0, k = 0;
    while (i < a->size && j < b->size) {
        if (a->data[i] < b->data[j]) {
            i++;
        } else if (a->data[i] > b->data[j]) {
            j++;
        } else {
            res->data[k++] = a->data[i++];
            j++;
        }
    }

    res->size = k;
    return 0;
}

int set_diff(const IntSet *a, const IntSet *b, IntSet *res) {
    if (a == NULL || b == NULL || res == NULL) {
        return 1;
    }
    if (res == a || res == b) {
        return 1;
    }

    if (prepare_res(res, a->size) != 0) {
        return 1;
    }

    int i = 0, j = 0, k = 0;
    while (i < a->size && j < b->size) {
        if (a->data[i] < b->data[j]) {
            res->data[k++] = a->data[i++];
        } else if (a->data[i] > b->data[j]) {
            j++;
        } else {
            i++;
            j++;
        }
    }

    while (i < a->size) {
        res->data[k++] = a->data[i++];
    }

    res->size = k;
    return 0;
}
