#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "table.h"
#include "table_priv.h"

/* Função auxiliar */
char *strdup_c(const char *s) {
    if (!s) return NULL;

    size_t len = strlen(s) + 1;
    char *copy = malloc(len);
    if (!copy) return NULL;

    memcpy(copy, s, len);
    return copy;
}

/* Criação da tabela                                  */
struct table *create_table(int ncols) {
    // Verifica se o número de colunas é válido segundo o enunciado
    // A tabela deve ter entre 1 e 26 colunas
    if (ncols < 1 || ncols > 26)    
        return NULL;

    // Aloca memória dinâmica para uma estrutura Table
    struct table *t = malloc(sizeof(struct table));
    if (!t)
        return NULL;

    t->ncols = ncols;
    t->nrows = 0;
    t->capacity = 4;

    // Aloca memória para o array de linhas
    t->rows = malloc(sizeof(char **) * t->capacity);
        if (!t->rows) {
        free(t);
        return NULL;
    }

    // Aloca memória para o nome da coluna
    t->colName = malloc(sizeof(char *) * ncols);
    if (!t->colName) {
        free(t->rows);
        free(t);
    return NULL;
    }

    /*inicializar os ponteiros a apontar p/null*/
    for (int j = 0; j < ncols; j++)
        t->colName[j] = NULL;

    return t;
}

/* Libertação da memória */
void table_destroy(struct table *t) {
    if (!t)
        return;

    /* libertar dados */
    for (int i = 0; i < t->nrows; i++) {
        for (int j = 0; j < t->ncols; j++) {
            free(t->rows[i][j]);
        }
        free(t->rows[i]);
    }
    free(t->rows);

    /* libertar nomes das colunas */
    if (t->colName) {
        for (int j = 0; j < t->ncols; j++) {
            free(t->colName[j]);
        }
        free(t->colName);
    }

    free(t);
}


/* Função auxiliar: adiciona uma linha vazia à tabela */
void table_add_row(struct table *t) {
    if (!t)
        return;

    if (t->nrows == t->capacity) {
        int new_cap = t->capacity * 2;
        char ***tmp = realloc(t->rows, sizeof(char **) * new_cap);
        if (!tmp){
            fprintf(stderr, "Erro de memória\n");
            exit(1);
        }  

        t->rows = tmp;
        t->capacity = new_cap;
    }

    t->rows[t->nrows] = malloc(sizeof(char *) * t->ncols);
    if (!t->rows[t->nrows]){
            fprintf(stderr, "Erro de memória\n");
            exit(1);        
    }

    for (int j = 0; j < t->ncols; j++)
        t->rows[t->nrows][j] = NULL;

    t->nrows++;
}



/* Save CSV  */
void table_save(const struct table *t, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f)
        return;

    /* escrever cabeçalho */
    for (int j = 0; j < t->ncols; j++) {
        if (t->colName && t->colName[j])
            fprintf(f, "%s", t->colName[j]);

        if (j < t->ncols - 1)
            fprintf(f, ",");
    }
    fprintf(f, "\n");

    /* escrever dados */
    for (int i = 0; i < t->nrows; i++) {
        for (int j = 0; j < t->ncols; j++) {
            if (t->rows[i][j])
                fprintf(f, "%s", t->rows[i][j]);

            if (j < t->ncols - 1)
                fprintf(f, ",");
        }
        fprintf(f, "\n");
    }

    fclose(f);
}



