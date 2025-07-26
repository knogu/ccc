#include "common.h"
#include "hashtable.h"

void gen_addr(Node *node) {
    Var var;
    tableGet(varMap, node->lhs->var_name, &var);
    printf("  lea rax, [rbp=%d]", var.offset);
    printf("  push");
}

void gen(Node *node) {
    if (node->kind == ND_NUM) {
        printf("  push %d\n", node->val);
        return;
    }

    if (node->kind == ND_RETURN) {
        gen(node->ret);
        printf("  pop rax\n");
        printf("  ret\n");
        return;
    }

    if (node->kind == ND_EXPR_STMT) {
        gen(node->expr);
        printf("  add rsp, 8\n");
        return;
    }

    if (node->kind == ND_VAR) {
        gen_addr(node);
        printf("  mov qword [rax], rax\n");
        return;
    }

    if (node->kind == ND_ASSIGN) {
        gen_addr(node->lhs);
        printf("  pop rdi\n");
        gen(node->rhs);
        printf("  pop rax\n");
        printf("  mov qword [rdi], rax\n");
        return;
    }

    gen(node->lhs);
    gen(node->rhs);

    printf("  pop rdi\n");
    printf("  pop rax\n");

    switch (node->kind) {
        case ND_ADD:
            printf("  add rax, rdi\n");
            break;
        case ND_SUB:
            printf("  sub rax, rdi\n");
            break;
        case ND_MUL:
            printf("  imul rax, rdi\n");
            break;
        case ND_DIV:
            printf("  cqo\n");
            printf("  idiv rdi\n");
            break;
        case ND_EQ:
            printf("  cmp rax, rdi\n");
            printf("  sete al\n");
            printf("  movzx rax, al\n");
            break;
        case ND_NEQ:
            printf("  cmp rax, rdi\n");
            printf("  setne al\n");
            printf("  movzx rax, al\n");
            break;
        case ND_LT:
            printf("  cmp rax, rdi\n");
            printf("  setl al\n");
            printf("  movzx rax, al\n");
            break;
        case ND_LTE:
            printf("  cmp rax, rdi\n");
            printf("  setle al\n");
            printf("  movzx rax, al\n");
            break;
    }

    printf("  push rax\n");
}
