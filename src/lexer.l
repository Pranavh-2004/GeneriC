%{
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "parser.tab.h"

char current_token[256];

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

static void update_token(void) {
    strncpy(current_token, yytext, sizeof(current_token) - 1);
    current_token[sizeof(current_token) - 1] = '\0';
}
%}

%option noyywrap
%option yylineno
%option noinput
%option nounput

IDPAT   [a-zA-Z_][a-zA-Z0-9_]*
NUMBER  ([0-9]+(\.[0-9]+)?|\.[0-9]+)

%%

"if"        { update_token(); return IF; }
"else"      { update_token(); return ELSE; }
"do"        { update_token(); return DO; }
"while"     { update_token(); return WHILE; }

"<="        { update_token(); return LE; }
">="        { update_token(); return GE; }
"=="        { update_token(); return EQ; }
"!="        { update_token(); return NE; }

{IDPAT}      { update_token(); yylval.str = xstrdup(yytext); return ID; }
{NUMBER}     { update_token(); yylval.str = xstrdup(yytext); return NUMBER; }

"+"         { update_token(); return '+'; }
"-"         { update_token(); return '-'; }
"*"         { update_token(); return '*'; }
"/"         { update_token(); return '/'; }
"="         { update_token(); return '='; }
"<"         { update_token(); return '<'; }
">"         { update_token(); return '>'; }
"("         { update_token(); return '('; }
")"         { update_token(); return ')'; }
"{"         { update_token(); return '{'; }
"}"         { update_token(); return '}'; }
";"         { update_token(); return ';'; }

[ \t\r\n]+  { /* skip */ }
"//".*      { /* skip */ }
"/*"([^*]|\*+[^*/])*\*+"/"  { /* skip */ }

.           { update_token(); return yytext[0]; }

%%
