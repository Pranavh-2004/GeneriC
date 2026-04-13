#include <stdio.h>

#include "ast.h"
#include "icg.h"

extern FILE *yyin;
int yyparse(void);
extern ASTNode *g_root;

int main(int argc, char **argv) {
    FILE *file = NULL;
    int parse_status;

    if (argc > 1) {
        file = fopen(argv[1], "r");
        if (!file) {
            fprintf(stderr, "Error: Cannot open file '%s'\n", argv[1]);
            return 1;
        }
        yyin = file;
    }

    parse_status = yyparse();

    if (parse_status == 0) {
        printf("AST Postorder:\n");
        ast_print_postorder_program(g_root);
        printf("\nThree-Address Code (Quadruples):\n");
        icg_generate(g_root);
    }

    if (file) {
        fclose(file);
    }

    ast_free_program(g_root);
    return (parse_status == 0) ? 0 : 1;
}
