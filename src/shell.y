
%code requires {
    #include "shell.h"
}

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "shell.h"

extern Pipeline *parsed_pipeline;

int yylex(void);
void yyerror(const char *message);
%}

%define parse.error verbose

%union {
    char *str;
    Command *cmd;
    Pipeline *pipeline;
}

%token <str> WORD
%token INPUT OUTPUT APPEND PIPE BACKGROUND EQUAL NEWLINE INVALID

%type <cmd> simple_command
%type <pipeline> pipeline

%destructor { free($$); } <str>
%destructor { free_command($$); } <cmd>
%destructor { free_pipeline($$); } <pipeline>

%%

input:
      NEWLINE
    | pipeline NEWLINE
      {
          parsed_pipeline = $1;
      }
    | pipeline
      {
          parsed_pipeline = $1;
      }
    | error NEWLINE
      {
          yyerrok;
      }
    ;

pipeline:
      simple_command
      {
          $$ = calloc(1, sizeof(Pipeline));

          if ($$ == NULL)
          {
              fprintf(stderr, "Memory allocation failed.\n");
              exit(EXIT_FAILURE);
          }

          $$->left = $1;
          $$->right = NULL;
      }
    | simple_command PIPE simple_command
      {
          $$ = calloc(1, sizeof(Pipeline));

          if ($$ == NULL)
          {
              fprintf(stderr, "Memory allocation failed.\n");
              exit(EXIT_FAILURE);
          }

          $$->left = $1;
          $$->right = $3;
      }
    ;

simple_command:
      WORD
      {
          $$ = create_command();

          if ($$ == NULL)
          {
              fprintf(stderr, "Memory allocation failed.\n");
              exit(EXIT_FAILURE);
          }

          add_argument($$, $1);
          free($1);
      }
    | simple_command WORD
      {
          add_argument($1, $2);
          free($2);
          $$ = $1;
      }
    | simple_command INPUT WORD
      {
          free($1->input_file);
          $1->input_file = expand_variables($3);
          free($3);
          $$ = $1;
      }
    | simple_command OUTPUT WORD
      {
          free($1->output_file);
          $1->input_file = expand_variables($3);
          $1->append_output = 0;
          free($3);
          $$ = $1;
      }
    | simple_command APPEND WORD
      {
          free($1->output_file);
          $1->input_file = expand_variables($3);
          $1->append_output = 1;
          free($3);
          $$ = $1;
      }
    ;

%%

void yyerror(const char *message)
{
    fprintf(stderr, "Syntax error: %s\n", message);
}

