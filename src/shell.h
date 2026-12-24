
#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Command {
    char **argv;
    int argc;
    int capacity;

    char *input_file;
    char *output_file;
    int append_output;

} Command;

typedef struct Pipeline {
    Command *left;
    Command *right;
} Pipeline;

extern Pipeline *parsed_pipeline;

char *expand_variables(const char *input);

Command *create_command(void);
void add_argument(Command *cmd, char *argument);
void free_command(Command *cmd);

void free_pipeline(Pipeline *pipeline);

void execute_pipeline(Pipeline *pipeline);

int execute_builtin(Command *cmd);

#endif
