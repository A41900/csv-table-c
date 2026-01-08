#include "table.h"

int main(void) {
    struct table *t = table_load_csv("frutas.csv");
    table_save(t, "out.csv");
    table_destroy(t);
}
