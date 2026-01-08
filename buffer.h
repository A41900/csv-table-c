#ifndef BUFFER_H
#define BUFFER_H

struct buffer {
    char **data;
    int len;
    int cap;
};

int buffer_push(struct buffer *b, char *s_owned);
void buffer_free(struct buffer *b);

#endif