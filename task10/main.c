#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_VARS 26
#define MAX_EXPR_LEN 256

typedef enum {
    TOK_VAR,
    TOK_AND,
    TOK_OR,
    TOK_NOT,
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_END,
    TOK_ERROR
} TokenType;

typedef struct {
    TokenType type;
    char var;
} Token;

typedef struct {
    const char *input;
    size_t pos;
} Lexer;

void lexer_init(Lexer *l, const char *s) {
    l->input = s;
    l->pos = 0;
}

static void skip_spaces(Lexer *l) {
    while (l->input[l->pos] && isspace(l->input[l->pos]))
        l->pos++;
}

Token lexer_next(Lexer *l) {
    skip_spaces(l);
    if (!l->input[l->pos]) return (Token){TOK_END, 0};

    if (isalpha(l->input[l->pos])) {
        char word[4] = {0};
        int i = 0;
        while (l->input[l->pos] && isalpha(l->input[l->pos]) && i < 3) {
            word[i++] = toupper(l->input[l->pos]);
            l->pos++;
        }
        word[i] = '\0';
        if (strcmp(word, "AND") == 0) return (Token){TOK_AND, 0};
        if (strcmp(word, "OR") == 0)  return (Token){TOK_OR, 0};
        if (strcmp(word, "NOT") == 0) return (Token){TOK_NOT, 0};
        if (i == 1 && word[0] >= 'A' && word[0] <= 'Z')
            return (Token){TOK_VAR, word[0]};
        return (Token){TOK_ERROR, 0};
    }
    char c = l->input[l->pos];
    l->pos++;
    if (c == '(') return (Token){TOK_LPAREN, 0};
    if (c == ')') return (Token){TOK_RPAREN, 0};
    return (Token){TOK_ERROR, 0};
}

typedef struct ExprNode ExprNode;
struct ExprNode {
    int type; // 0: var, 1: not, 2: and, 3: or
    union {
        char var;
        struct { ExprNode *left; ExprNode *right; } bin;
        struct { ExprNode *child; } un;
    } u;
};

ExprNode* new_var_node(char v) {
    ExprNode *n = malloc(sizeof(ExprNode));
    n->type = 0;
    n->u.var = v;
    return n;
}

ExprNode* new_not_node(ExprNode *c) {
    ExprNode *n = malloc(sizeof(ExprNode));
    n->type = 1;
    n->u.un.child = c;
    return n;
}

ExprNode* new_bin_node(int type, ExprNode *l, ExprNode *r) {
    ExprNode *n = malloc(sizeof(ExprNode));
    n->type = type;
    n->u.bin.left = l;
    n->u.bin.right = r;
    return n;
}

void free_ast(ExprNode *n) {
    if (!n) return;
    if (n->type == 0) { free(n); return; }
    if (n->type == 1) {
        free_ast(n->u.un.child);
        free(n);
    } else {
        free_ast(n->u.bin.left);
        free_ast(n->u.bin.right);
        free(n);
    }
}

// Парсер
typedef struct {
    Lexer lex;
    Token cur;
} Parser;

void parser_init(Parser *p, const char *s) {
    lexer_init(&p->lex, s);
    p->cur = lexer_next(&p->lex);
}

static void parser_advance(Parser *p) {
    p->cur = lexer_next(&p->lex);
}

static void parser_expect(Parser *p, TokenType t) {
    if (p->cur.type != t) {
        fprintf(stderr, "Syntax error: unexpected token\n");
        exit(1);
    }
    parser_advance(p);
}

static ExprNode* parse_expr(Parser *p);
static ExprNode* parse_term(Parser *p);
static ExprNode* parse_factor(Parser *p);

static ExprNode* parse_expr(Parser *p) {
    ExprNode *node = parse_term(p);
    while (p->cur.type == TOK_OR) {
        parser_advance(p);
        ExprNode *right = parse_term(p);
        node = new_bin_node(3, node, right);
    }
    return node;
}

static ExprNode* parse_term(Parser *p) {
    ExprNode *node = parse_factor(p);
    while (p->cur.type == TOK_AND) {
        parser_advance(p);
        ExprNode *right = parse_factor(p);
        node = new_bin_node(2, node, right);
    }
    return node;
}

static ExprNode* parse_factor(Parser *p) {
    if (p->cur.type == TOK_NOT) {
        parser_advance(p);
        ExprNode *child = parse_factor(p);
        return new_not_node(child);
    }
    if (p->cur.type == TOK_LPAREN) {
        parser_advance(p);
        ExprNode *node = parse_expr(p);
        parser_expect(p, TOK_RPAREN);
        return node;
    }
    if (p->cur.type == TOK_VAR) {
        char v = p->cur.var;
        parser_advance(p);
        return new_var_node(v);
    }
    fprintf(stderr, "Syntax error: unexpected token\n");
    exit(1);
}

ExprNode* parse(const char *s) {
    Parser p;
    parser_init(&p, s);
    ExprNode *node = parse_expr(&p);
    if (p.cur.type != TOK_END) {
        fprintf(stderr, "Syntax error: extra tokens\n");
        exit(1);
    }
    return node;
}

// Сбор переменных
typedef struct {
    char vars[MAX_VARS];
    int count;
} VarSet;

static void collect_vars(ExprNode *node, VarSet *set) {
    if (!node) return;
    if (node->type == 0) {
        char v = node->u.var;
        for (int i = 0; i < set->count; i++)
            if (set->vars[i] == v) return;
        set->vars[set->count++] = v;
    } else if (node->type == 1) {
        collect_vars(node->u.un.child, set);
    } else {
        collect_vars(node->u.bin.left, set);
        collect_vars(node->u.bin.right, set);
    }
}

int cmp_char(const void *a, const void *b) {
    return *(char*)a - *(char*)b;
}

bool eval(ExprNode *node, bool *values, char *vars, int n) {
    if (node->type == 0) {
        char v = node->u.var;
        for (int i = 0; i < n; i++)
            if (vars[i] == v) return values[i];
        return false;
    }
    if (node->type == 1) {
        return !eval(node->u.un.child, values, vars, n);
    }
    if (node->type == 2) {
        return eval(node->u.bin.left, values, vars, n) && eval(node->u.bin.right, values, vars, n);
    }
    if (node->type == 3) {
        return eval(node->u.bin.left, values, vars, n) || eval(node->u.bin.right, values, vars, n);
    }
    return false;
}

int main() {
    char expr[MAX_EXPR_LEN];
    if (!fgets(expr, sizeof(expr), stdin)) {
        return 1;
    }
    expr[strcspn(expr, "\n")] = '\0';

    ExprNode *ast = parse(expr);

    VarSet var_set = { .count = 0 };
    collect_vars(ast, &var_set);
    qsort(var_set.vars, var_set.count, sizeof(char), cmp_char);

    for (int i = 0; i < var_set.count; i++)
        printf("%c ", var_set.vars[i]);
    printf("Result\n");

    int n = var_set.count;
    int total = 1 << n;
    for (int mask = 0; mask < total; mask++) {
        bool values[MAX_VARS];
        for (int i = 0; i < n; i++) {
            values[i] = (mask >> (n - 1 - i)) & 1;
            printf("%d ", values[i]);
        }
        bool res = eval(ast, values, var_set.vars, n);
        printf("%d\n", res);
    }

    free_ast(ast);
    return 0;
}
