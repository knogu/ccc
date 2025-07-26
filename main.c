#include "common.h"
#include "tokenize.h"
#include "parse.h"
#include "gen.h"

int main(int argc, char **argv) {
    if (argc != 2)
        error("%s: invalid number of arguments", argv[0]);

    user_input = argv[1];
    token = tokenize();

    Table *m = calloc(1, sizeof(Table));
    m->count = 0;
    m->capacity = 0;
    m->entries = NULL;

    varMap = m;
    Node *node = program();

    printf("global main\n");
    printf("main:\n");

    while (node) {
        gen(node);
        if (node->kind == ND_RETURN) {
            break;
        }
        node = node->next;
    }

    return 0;
}
