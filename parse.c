#include "common.h"

#include "tokenize.h"
#include "parse.h"
#include "hashtable.h"

Node *new_node(NodeKind kind) {
    Node *node = calloc(1, sizeof(Node));
    node->kind = kind;
    return node;
}

Node *new_return(Node *ret) {
    Node* node = new_node(ND_RETURN);
    node->ret = ret;
    return node;
}

Node *new_expr_stmt(Node *expr) {
    Node* node = new_node(ND_EXPR_STMT);
    node->expr = expr;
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

Node *new_variable(char* name) {
    Var *var = calloc(1, sizeof(Var));
    var->name = name;
    var->offset = varMap->count * 8;

    tableSet(varMap, name, *var);
    Node *node = new_node(ND_VAR);
    node->var_name = name;
    return node;
}

Node *expr();
Node *mul();
Node *primary();
Node *add();
Node *relational();
Node *stmt();
Node *unary();
Node *equality();
Node *assign();

Node *program() {
    Node *first = stmt();
    Node *node = first;

    while (!at_eof()) {
        node->next = stmt();
        node = node->next;
    }
    return first;
}

// stmt = "return" expr ";"
//      | expr ";"
Node *stmt() {
    bool is_return = consume("return");
    Node *node = expr();
    consume(";");

    if (is_return) {
        node = new_return(node);
    } else {
        node = new_expr_stmt(node);
    }

    return node;
}

Node *expr() {
    return assign();
}

Node *assign() {
    Node *node = equality();

    if (consume("=")) {
        node = new_binary(ND_ASSIGN, node, assign());
    }
    return node;
}

// equality = relational ("==" relational | "!=" relational)*
Node *equality() {
    Node *node = relational();

    for (;;) {
        if (consume("==")) {
            node = new_binary(ND_EQ, node, relational());
        } else if (consume("!=")) {
            node = new_binary(ND_NEQ, node, relational());
        } else {
            return node;
        }
    }
}

// relational = add ("<" add | "<=" add | ">" add | ">=" add)*
Node *relational() {
    Node *node = add();

    for (;;) {
        if (consume("<")) {
            node = new_binary(ND_LT, node, add());
        } else if (consume("<=")) {
            node = new_binary(ND_LTE, node, add());
        } else if (consume(">")) {
            node = new_binary(ND_LT, add(), node);
        } else if (consume(">=")) {
            node = new_binary(ND_LTE, add(), node);
        } else {
            return node;
        }
    }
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

// primary = "(" expr ")" | ident | num
Node *primary() {
    if (consume("(")) {
        Node *node = expr();
        expect(')');
        return node;
    }

    if (token->kind == TK_NUM) {
        Node *node = new_num(token->val);
        token = token->next;
        return node;
    }

    if (token->kind == TK_IDENT) {
        Node *node = new_variable(token->str);
        token = token->next;
        return node;
    }

    error("unexpected primary");
}
