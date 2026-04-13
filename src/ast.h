#ifndef AST_H
#define AST_H

typedef enum NodeType {
    NODE_ASSIGN,
    NODE_IF,
    NODE_DO_WHILE,
    NODE_BINOP,
    NODE_COND,
    NODE_ID,
    NODE_NUM
} NodeType;

typedef struct ASTNode {
    NodeType type;
    char *value;
    struct ASTNode *child1;
    struct ASTNode *child2;
    struct ASTNode *child3;
    struct ASTNode *next;
} ASTNode;

ASTNode *ast_create_id(const char *name);
ASTNode *ast_create_num(const char *num);
ASTNode *ast_create_binop(const char *op, ASTNode *left, ASTNode *right);
ASTNode *ast_create_cond(const char *relop, ASTNode *left, ASTNode *right);
ASTNode *ast_create_assign(ASTNode *lhs, ASTNode *rhs);
ASTNode *ast_create_if(ASTNode *cond, ASTNode *then_block, ASTNode *else_block);
ASTNode *ast_create_do_while(ASTNode *body, ASTNode *cond);
ASTNode *ast_append(ASTNode *list, ASTNode *stmt);

void ast_print_postorder_program(const ASTNode *program_root);
void ast_free_program(ASTNode *program_root);

#endif
