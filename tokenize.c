#include "common.h"

void error(char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\n");
    exit(1);
}

void error_at(char *loc, char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);

    int pos = loc - user_input;
    fprintf(stderr, "%s\n", user_input);
    fprintf(stderr, "%*s", pos, "");
    fprintf(stderr, "^ ");
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\n");
    exit(1);
}

bool consume(char* op) {
    if (token->kind != TK_RESERVED) return false;
    int i = 0;
    while (token->str[i] != '\0') {
        if (token->str[i] != op[i]) {
            return false;
        }
        i += 1;
    }

    token = token -> next;
    return true;
}

//int consume_number() {
//    if (token->kind != TK_NUM) {
//        return false;
//    }
//    int val = token->val;
//    token = token->next;
//    return val;
//}

void expect(char op) {
    if (token->kind != TK_RESERVED || token->str[0] != op) {
        error_at(token->str, "expected '%c'", op);
    }
    token = token->next;
}

int expect_number() {
    if (token->kind != TK_NUM) {
        error_at(token->str, "expected a number");
    }

    int val = token->val;
    token = token->next;
    return val;
}

bool at_eof() {
    return token->kind == TK_EOF;
}

Token *new_token(TokenKind kind, Token* cur, char *str, int token_len) {
    Token *tok = calloc(1, sizeof(Token));
    tok->kind = kind;
    char *token_str = malloc(token_len + 1);
    for (int i = 0; i < token_len; i++) {
        token_str[i] = str[i];
    }
    token_str[token_len] = '\0';
    tok->str = token_str;
    cur->next = tok;
    return tok;
}

int start_with(char* a, char* b) {
    int i = 0;
    while (b[i] != '\0') {
        if (a[i] != b[i]) {
            return -1;
        }
        i++;
    }
    return i;
}

int is_reserved(char *input) {
    char *reserved_words[] = {
            "return",
            "==", "!=", "<=", ">=",
            ">", "<", "+", "-", "*", "/", "(", ")", ";", "="
    };
    int count = sizeof(reserved_words) / sizeof(reserved_words[0]);
    for (int i = 0; i < count; i++) {
        int len = start_with(input, reserved_words[i]);
        if (0 < len) {
            return len;
        }
    }
    return -1;
}

bool is_digit(char c) {
    return '0' <= c && c <= '9';
}

int is_number(char *input) {
    if (!is_digit(*input)) {
        return false;
    }
    int i = 0;
    while (true) {
        if (!is_digit(input[i])) {
            return i;
        }
        i += 1;
    }
}

bool is_alpha(char c) {
    return 'a' <= c && c <= 'z';
}

int is_ident(char *input) {
    if (!is_alpha(*input)) {
        return false;
    }
    int i = 0;
    while (true) {
        if (!is_alpha(input[i]) && !is_digit(input[i])) {
            return i;
        }
        i += 1;
    }
}

Token *tokenize() {
    char *p = user_input;
    Token head;
    head.next = NULL;
    Token *cur = &head;

    while (*p) {
        if (isspace(*p)) {
            p++;
            continue;
        }

        int len = is_reserved(p);
        if (0 < len) {
            cur = new_token(TK_RESERVED, cur, p, len);
            p += len;
            continue;
        }

        len = is_number(p);
        if (0 < len) {
            cur = new_token(TK_NUM, cur, p, len);
            cur->val = strtol(p, &p, 10);
            // p += len is done by `strtol`
            continue;
        }

        len = is_ident(p);
        if (0 < len) {
            cur = new_token(TK_IDENT, cur, p, len);
            p += len;
            continue;
        }

        error_at(p, "invalid token");
    }

    new_token(TK_EOF, cur, p, 0);
    return head.next;
}
