/* table.h — API pública para manipulação de tabelas */
#ifndef TABLE_H
#define TABLE_H

#include <stdbool.h> 

struct table;

/* criação e destruição */
struct table *create_table(int ncols);
void table_destroy(struct table *t);
void table_add_row(struct table *t);

/* I/O CSV */
struct table *table_load_csv(const char *filename);
void table_save(const struct table *t, const char *filename);

/* operações */
struct table *table_filter(
    const struct table *table,
    bool (*predicate)(const void *row, const void *context),
    const void *context
);

#endif