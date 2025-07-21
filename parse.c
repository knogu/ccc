#include "common.h"

#include "tokenize.h"
#include "parse.h"

Node *new_node(NodeKind kind) {
    Node *node = calloc(1, sizeof(Node));
    node->kind = kind;
    return node;
}

Node *new_binary(NodeKind kind, Node *lhs, Node *rhs) {
    Node *node = new_node(kind);
    node->lhs = lhs;
    node->rhs = rhs;
    return node;
}

Node *new_num(int val) {
    Node *node = new_node(ND_NUM);
    node->val = val;
    return node;
}

Node *expr();
Node *mul();
Node *primary();
Node *add();

// expr    = relational ("==" relational | "!=" relational)*
Node *expr() {
    Node *node = add();

    if (consume("==")) {
        node = new_binary(ND_EQ, node, add());
    } else if (consume("!=")) {
        node = new_binary(ND_NEQ, node, add());
    }
    return node;
}

// add = mul ("+" mul | "-" mul)*
Node *add() {
    Node *node = mul();

    for (;;) {
        if (consume("+")) {
            node = new_binary(ND_ADD, node, mul());
        } else if (consume("-")) {
            node = new_binary(ND_SUB, node, mul());
        } else{
            return node;
        }
    }
}

// mul     = unary ("*" unary | "/" unary)*
Node *mul() {
    Node *node = unary();

    for (;;) {
        if (consume("*")) {
            node = new_binary(ND_MUL, node, unary());
        } else if (consume("/")) {
            node = new_binary(ND_DIV, node, unary());
        } else {
            return node;
        }
    }
}

// unary = ("+" | "-")? unary
//       | primary
Node *unary() {
    if (consume("-")) {
        return new_binary(ND_SUB, new_num(0), unary());
    }
    if (consume("+")) {
        return unary();
    }
    return primary();
}

// primary = num | "(" expr ")"
Node *primary() {
    if (consume("(")) {
        Node *node = expr();
        expect(')');
        return node;
    }

    return new_num(expect_number());
}
