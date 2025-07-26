#pragma once
#include <ctype.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    TK_RESERVED,
    TK_NUM,
    TK_IDENT,
    TK_EOF,
} TokenKind;

typedef struct Token Token;
struct Token {
    TokenKind kind;
    Token *next;
    int val;
    char *str;
};

typedef struct Var {
    char *name;
    int offset;
    // todo: add Type info
} Var;

typedef struct {
    char* key;
    Var var;
} Entry;

typedef struct {
    int count;
    int capacity;
    Entry* entries;
} Table;

char *user_input;

Token *token;

Table *varMap;

// node
typedef enum {
    ND_ADD,
    ND_SUB,
    ND_MUL,
    ND_DIV,
    ND_NUM,
    ND_EQ,
    ND_NEQ,
    ND_LT,
    ND_LTE,
    ND_RETURN,
    ND_EXPR_STMT,
    ND_VAR,
    ND_ASSIGN,
//    ND_ADDR,
} NodeKind;

typedef struct Node Node;

struct Node {
    NodeKind kind;
    Node *lhs;
    Node *rhs;
    Node *next;
    Node *ret;
    Node *expr;
    char *var_name;
    int val;
};

void error(char *fmt, ...);
