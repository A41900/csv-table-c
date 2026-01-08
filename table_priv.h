#ifndef TABLE_PRIV_H
#define TABLE_PRIV_H

/* Definição interna da estrutura da tabela.
 * Não faz parte da API pública.
 */

struct table {
    int ncols;
    int nrows;
    int capacity;
    char ***rows;
    char **colName;
};

#endif
