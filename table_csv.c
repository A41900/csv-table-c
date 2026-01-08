#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#include <csv.h>

#include "table.h"
#include "table_priv.h"
#include "buffer.h"

#define READ_BUF_SIZE 4096

struct load_ctx {
    struct table *t;
    struct buffer header;
    struct buffer row;
    int failed;
    int seen_header;
};

char *strdup_c(const char *s);

static void handle_header_row(struct load_ctx *ctx);

/* remove espaços */
static char *trim(char *s) {
    char *end;

    /* remover espaços à esquerda */
    while (*s && isspace((unsigned char)*s))
        s++;

    if (*s == 0)
        return s;

    /* remover espaços à direita */
    end = s + strlen(s) - 1;
    while (end > s && isspace((unsigned char)*end))
        end--;

    end[1] = '\0';
    return s;
}


static void ctx_fail(struct load_ctx *ctx) {
    if (ctx) ctx->failed = 1;
}


static void field_cb(void *data, size_t len, void *user_data) {
    struct load_ctx *ctx = (struct load_ctx *)user_data;
    if (!ctx || ctx->failed) return;

    /* libcsv fornece bytes sem '\0' */
    char *s = malloc(len + 1);
    if (!s) {
        ctx_fail(ctx);
        return;
    }

    memcpy(s, data, len);
    s[len] = '\0';

    /* trim pode devolver ponteiro interno -> duplicar */
    char *clean_ptr = trim(s);
    char *clean = strdup_c(clean_ptr);
    free(s);

    if (!clean) {
        ctx_fail(ctx);
        return;
    }

    /* decidir destino do campo */
    struct buffer *dst = ctx->seen_header
                       ? &ctx->row
                       : &ctx->header;

    if (!buffer_push(dst, clean)) {
        free(clean);
        ctx_fail(ctx);
    }
}



static void row_cb(int c, void *user_data) {
    (void)c;
    struct load_ctx *ctx = (struct load_ctx *)user_data;
    if (!ctx || ctx->failed) return;

    if (!ctx->seen_header)
        return handle_header_row(ctx);


    if (ctx->row.len == 0) return;

    /* CSV bem formado, mas não crashar se algo correr mal */
    if (!ctx->t || ctx->row.len != ctx->t->ncols) {
        ctx_fail(ctx);
        return;
    }

    table_add_row(ctx->t);
    int i = ctx->t->nrows - 1;

    for (int j = 0; j < ctx->t->ncols; ++j) {
        ctx->t->rows[i][j] = ctx->row.data[j];
        ctx->row.data[j] = NULL;
    }

    ctx->row.len = 0;
}


static void handle_header_row(struct load_ctx *ctx) {
    if (ctx->header.len == 0) return;

    ctx->t = create_table(ctx->header.len);
    if (!ctx->t) { ctx_fail(ctx); return; }

    for (int j = 0; j < ctx->t->ncols; ++j) {
        ctx->t->colName[j] = ctx->header.data[j];
        ctx->header.data[j] = NULL;
    }

    ctx->seen_header = 1;
    ctx->header.len = 0;
}


struct table *table_load_csv(const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        fprintf(stderr, "Erro ao abrir '%s': %s\n", filename, strerror(errno));
        return NULL;
    }

    struct csv_parser p;
    if (csv_init(&p, 0) != 0) {
        fprintf(stderr, "Erro: csv_init falhou\n");
        fclose(f);
        return NULL;
    }

    csv_set_delim(&p, ',');
    csv_set_quote(&p, '"');

    struct load_ctx ctx;
    memset(&ctx, 0, sizeof(ctx));

    unsigned char buf[READ_BUF_SIZE];
    while (!feof(f)) {
        size_t n = fread(buf, 1, sizeof(buf), f);
        if (ferror(f)) {
            fprintf(stderr, "Erro: leitura falhou: %s\n", strerror(errno));
            ctx.failed = 1;
            break;
        }
        if (n == 0) break;

        size_t parsed = csv_parse(&p, buf, n, field_cb, row_cb, &ctx);
        if (parsed != n) {
            fprintf(stderr, "Erro: csv_parse falhou: %s\n", csv_strerror(csv_error(&p)));
            ctx.failed = 1;
            break;
        }
        if (ctx.failed) break;
    }

    if (!ctx.failed) {
        if (csv_fini(&p, field_cb, row_cb, &ctx) != 0) {
            fprintf(stderr, "Erro: csv_fini falhou: %s\n", csv_strerror(csv_error(&p)));
            ctx.failed = 1;
        }
    }

    csv_free(&p);
    fclose(f);

    /* limpar temporários */
    buffer_free(&ctx.header);
    buffer_free(&ctx.row);

    if (ctx.failed || !ctx.seen_header) {
        table_destroy(ctx.t);
        return NULL;
    }

    return ctx.t;
}
