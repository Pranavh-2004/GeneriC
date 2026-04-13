%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"

int yylex(void);
void yyerror(const char *msg);

extern int yylineno;
extern FILE *yyin;
extern char current_token[256];

ASTNode *g_root = NULL;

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
%}

%error-verbose

%union {
    char *str;
    void *node;
}

%token <str> ID NUMBER
%token IF ELSE DO WHILE
%token LE GE EQ NE

%left '+' '-'
%left '*' '/'

%type <node> program stmt_list stmt assignment expr operand condition if_stmt do_while_stmt
%type <str> relop

%%

program
    : stmt_list
      {
          g_root = $1;
          $$ = $1;
      }
    ;

stmt_list
    : /* empty */
      {
          $$ = NULL;
      }
    | stmt_list stmt
      {
          $$ = ast_append($1, $2);
      }
    ;

stmt
    : assignment ';'
      {
          $$ = $1;
      }
    | if_stmt
      {
          $$ = $1;
      }
    | do_while_stmt
      {
          $$ = $1;
      }
    ;

assignment
    : ID '=' expr
      {
          ASTNode *lhs = ast_create_id($1);
          $$ = ast_create_assign(lhs, $3);
          free($1);
      }
    ;

if_stmt
    : IF '(' condition ')' '{' stmt_list '}' ELSE '{' stmt_list '}'
      {
          $$ = ast_create_if($3, $6, $10);
      }
    ;

do_while_stmt
    : DO '{' stmt_list '}' WHILE '(' condition ')' ';'
      {
          $$ = ast_create_do_while($3, $7);
      }
    ;

condition
    : operand relop operand
      {
          $$ = ast_create_cond($2, $1, $3);
          free($2);
      }
    ;

relop
    : '<'   { $$ = xstrdup("<"); }
    | '>'   { $$ = xstrdup(">"); }
    | LE    { $$ = xstrdup("<="); }
    | GE    { $$ = xstrdup(">="); }
    | EQ    { $$ = xstrdup("=="); }
    | NE    { $$ = xstrdup("!="); }
    ;

expr
    : expr '+' expr
      {
          $$ = ast_create_binop("+", $1, $3);
      }
    | expr '-' expr
      {
          $$ = ast_create_binop("-", $1, $3);
      }
    | expr '*' expr
      {
          $$ = ast_create_binop("*", $1, $3);
      }
    | expr '/' expr
      {
          $$ = ast_create_binop("/", $1, $3);
      }
    | '(' expr ')'
      {
          $$ = $2;
      }
    | operand
      {
          $$ = $1;
      }
    ;

operand
    : ID
      {
          $$ = ast_create_id($1);
          free($1);
      }
    | NUMBER
      {
          $$ = ast_create_num($1);
          free($1);
      }
    ;

%%

void yyerror(const char *msg) {
    fprintf(stderr,
            "Syntax error at line %d, token '%s': %s\n",
            yylineno,
            current_token,
            msg);
}
