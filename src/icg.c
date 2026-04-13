#include "icg.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int temp_count = 0;
static int label_count = 0;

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

static char *new_temp(void) {
    char buf[32];
    snprintf(buf, sizeof(buf), "t%d", ++temp_count);
    return xstrdup(buf);
}

static char *new_label(void) {
    char buf[32];
    snprintf(buf, sizeof(buf), "L%d", ++label_count);
    return xstrdup(buf);
}

static void emit(const char *op, const char *arg1, const char *arg2, const char *result) {
    printf("(%s, %s, %s, %s)\n", op, arg1, arg2, result);
}

static char *gen_expr(const ASTNode *node);

static char *gen_condition(const ASTNode *node) {
    char *left;
    char *right;
    char *temp;

    left = gen_expr(node->child1);
    right = gen_expr(node->child2);
    temp = new_temp();

    emit(node->value, left, right, temp);

    free(left);
    free(right);
    return temp;
}

static char *gen_expr(const ASTNode *node) {
    char *left;
    char *right;
    char *temp;

    if (!node) {
        return xstrdup("-");
    }

    switch (node->type) {
    case NODE_ID:
    case NODE_NUM:
        return xstrdup(node->value);

    case NODE_BINOP:
        left = gen_expr(node->child1);
        right = gen_expr(node->child2);
        temp = new_temp();

        emit(node->value, left, right, temp);

        free(left);
        free(right);
        return temp;

    default:
        return xstrdup("-");
    }
}

static void gen_stmt_list(const ASTNode *stmt);

static void gen_stmt(const ASTNode *stmt) {
    char *rhs;
    char *cond;
    char *lfalse;
    char *lend;
    char *lstart;

    if (!stmt) {
        return;
    }

    switch (stmt->type) {
    case NODE_ASSIGN:
        rhs = gen_expr(stmt->child2);
        emit("=", rhs, "-", stmt->child1->value);
        free(rhs);
        break;

    case NODE_IF:
        cond = gen_condition(stmt->child1);
        lfalse = new_label();
        lend = new_label();

        emit("ifFalse", cond, "-", lfalse);
        gen_stmt_list(stmt->child2);
        emit("goto", "-", "-", lend);
        emit("label", "-", "-", lfalse);
        gen_stmt_list(stmt->child3);
        emit("label", "-", "-", lend);

        free(cond);
        free(lfalse);
        free(lend);
        break;

    case NODE_DO_WHILE:
        lstart = new_label();
        emit("label", "-", "-", lstart);
        gen_stmt_list(stmt->child1);
        cond = gen_condition(stmt->child2);
        emit("ifTrue", cond, "-", lstart);

        free(cond);
        free(lstart);
        break;

    default:
        break;
    }
}

static void gen_stmt_list(const ASTNode *stmt) {
    const ASTNode *cursor = stmt;

    while (cursor) {
        gen_stmt(cursor);
        cursor = cursor->next;
    }
}

void icg_generate(const ASTNode *program_root) {
    temp_count = 0;
    label_count = 0;
    gen_stmt_list(program_root);
}
