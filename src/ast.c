#include "ast.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *xstrdup(const char *s) {
    size_t len = strlen(s) + 1;
    char *copy = (char *)malloc(len);
    if (!copy) {
        fprintf(stderr, "Out of memory\n");
        exit(1);
    }
    memcpy(copy, s, len);
    return copy;
}

static ASTNode *ast_create(NodeType type, const char *value, ASTNode *c1, ASTNode *c2, ASTNode *c3) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    if (!node) {
        fprintf(stderr, "Out of memory\n");
        exit(1);
    }

    node->type = type;
    node->value = value ? xstrdup(value) : NULL;
    node->child1 = c1;
    node->child2 = c2;
    node->child3 = c3;
    node->next = NULL;
    return node;
}

ASTNode *ast_create_id(const char *name) {
    return ast_create(NODE_ID, name, NULL, NULL, NULL);
}

ASTNode *ast_create_num(const char *num) {
    return ast_create(NODE_NUM, num, NULL, NULL, NULL);
}

ASTNode *ast_create_binop(const char *op, ASTNode *left, ASTNode *right) {
    return ast_create(NODE_BINOP, op, left, right, NULL);
}

ASTNode *ast_create_cond(const char *relop, ASTNode *left, ASTNode *right) {
    return ast_create(NODE_COND, relop, left, right, NULL);
}

ASTNode *ast_create_assign(ASTNode *lhs, ASTNode *rhs) {
    return ast_create(NODE_ASSIGN, "=", lhs, rhs, NULL);
}

ASTNode *ast_create_if(ASTNode *cond, ASTNode *then_block, ASTNode *else_block) {
    return ast_create(NODE_IF, "ifelse", cond, then_block, else_block);
}

ASTNode *ast_create_do_while(ASTNode *body, ASTNode *cond) {
    return ast_create(NODE_DO_WHILE, "dowhile", body, cond, NULL);
}

ASTNode *ast_append(ASTNode *list, ASTNode *stmt) {
    ASTNode *tail;

    if (!stmt) {
        return list;
    }
    if (!list) {
        return stmt;
    }

    tail = list;
    while (tail->next) {
        tail = tail->next;
    }
    tail->next = stmt;
    return list;
}

static void ast_print_postorder_node(const ASTNode *node, int *first);

static void ast_print_postorder_list(const ASTNode *list, int *first) {
    const ASTNode *cursor = list;

    while (cursor) {
        ast_print_postorder_node(cursor, first);
        cursor = cursor->next;
    }
}

static void ast_print_postorder_node(const ASTNode *node, int *first) {
    if (!node) {
        return;
    }

    ast_print_postorder_list(node->child1, first);
    ast_print_postorder_list(node->child2, first);
    ast_print_postorder_list(node->child3, first);

    if (node->value) {
        if (!(*first)) {
            printf(" ");
        }
        printf("%s", node->value);
        *first = 0;
    }
}

void ast_print_postorder_program(const ASTNode *program_root) {
    const ASTNode *cursor = program_root;

    while (cursor) {
        int first = 1;
        ast_print_postorder_node(cursor, &first);
        printf("\n");
        cursor = cursor->next;
    }
}

static void ast_free_node(ASTNode *node);

static void ast_free_list(ASTNode *list) {
    ASTNode *cursor = list;
    ASTNode *next;

    while (cursor) {
        next = cursor->next;
        ast_free_node(cursor);
        cursor = next;
    }
}

static void ast_free_node(ASTNode *node) {
    if (!node) {
        return;
    }

    ast_free_list(node->child1);
    ast_free_list(node->child2);
    ast_free_list(node->child3);
    free(node->value);
    free(node);
}

void ast_free_program(ASTNode *program_root) {
    ASTNode *cursor = program_root;
    ASTNode *next;

    while (cursor) {
        next = cursor->next;
        ast_free_node(cursor);
        cursor = next;
    }
}
