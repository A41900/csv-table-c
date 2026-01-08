#include <stdbool.h>   // bool
#include <stddef.h>    // NULL (opcional, mas correto)
#include "table.h"     // struct table + API
#include "table_priv.h"

char *strdup_c(const char *s);

struct table *table_filter(
    const struct table *table,
    bool (*predicate)(const void *row, const void *context),
    const void *context
) {
    struct table *res = create_table(table->ncols);
    if (!res)
        return NULL;

    /* copiar nomes das colunas (colName já foi alocado em create_table) */
    for (int j = 0; j < table->ncols; j++) {
        if (table->colName[j])
            res->colName[j] = strdup_c(table->colName[j]);
    }

    /* filtrar linhas de dados */
    for (int i = 0; i < table->nrows; i++) {
        char **row = table->rows[i];

        if (predicate(row, context)) {
            table_add_row(res);

            for (int j = 0; j < table->ncols; j++) {
                if (row[j])
                    res->rows[res->nrows - 1][j] = strdup_c(row[j]);
            }
        }
    }
    return res;
}
