#include <stdlib.h>   
#include "buffer.h"

int buffer_push(struct buffer *b, char *s_owned) {
    if (b->len == b->cap) {
        int newcap = b->cap ? b->cap * 2 : 8;
        char **tmp = realloc(b->data, newcap * sizeof(*tmp));
        if (!tmp) return 0;
        b->data = tmp;
        b->cap = newcap;
    }
    b->data[b->len++] = s_owned;
    return 1;
}

void buffer_free(struct buffer *b) {
    if (!b || !b->data) return;

    for (int i = 0; i < b->len; ++i)
        free(b->data[i]);

    free(b->data);
    b->data = NULL;
    b->len = 0;
    b->cap = 0;
}
