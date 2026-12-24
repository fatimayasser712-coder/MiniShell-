
%option noyywrap
%option yylineno

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "shell.tab.h"
%}

WORD    [^ \t\r\n|<>&=#]+

%%

[ \t]+                  ;

^[ \t]*#[^\n]*          ;

">>"                    { return APPEND; }
"<"                     { return INPUT; }
">"                     { return OUTPUT; }
"|"                     { return PIPE; }
"&"                     { return BACKGROUND; }
"="                     { return EQUAL; }

\n                      { return NEWLINE; }

{WORD}                  {
                            yylval.str = strdup(yytext);

                            if (yylval.str == NULL)
                            {
                                fprintf(stderr, "Error: Memory allocation failed.\n");
                                exit(EXIT_FAILURE);
                            }

                            return WORD;
                        }

.                       { return INVALID; }

%%
