#include "common.h"
#include "tokenize.h"
#include "parse.h"
#include "gen.h"

int main(int argc, char **argv) {
    if (argc != 2)
        error("%s: invalid number of arguments", argv[0]);

    user_input = argv[1];
    token = tokenize();
    Node *node = program();

    printf("global main\n");
    printf("main:\n");

    while (node) {
        gen(node);
        printf("  pop rax\n");
        if (node->kind == ND_RETURN) {
            break;
        }
        node = node->next;
    }

    printf("  ret\n");
    return 0;
}
