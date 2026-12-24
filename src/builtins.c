
#include "shell.h"

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>

int execute_builtin(Command *cmd)
{
    if (cmd == NULL || cmd->argc == 0)
        return -1;

    if (strcmp(cmd->argv[0], "cd") == 0)
    {
        const char *directory;

        if (cmd->argc > 2)
        {
            fprintf(stderr, "cd: too many arguments\n");
            return 1;
        }

        if (cmd->argc == 1)
        {
            directory = getenv("HOME");

            if (directory == NULL)
            {
                fprintf(stderr, "cd: HOME not set\n");
                return 1;
            }
        }
        else
        {
            directory = cmd->argv[1];
        }

        if (chdir(directory) == -1)
        {
            perror("cd");
            return 1;
        }

        return 0;
    }

    if (strcmp(cmd->argv[0], "pwd") == 0)
    {
        char directory[PATH_MAX];

        if (getcwd(directory, sizeof(directory)) == NULL)
        {
            perror("pwd");
            return 1;
        }

        printf("%s\n", directory);
        return 0;
    }

    if (strcmp(cmd->argv[0], "exit") == 0)
    {
        if (cmd->argc > 2)
        {
            fprintf(stderr, "exit: too many arguments\n");
            return 1;
        }

        int status = 0;

        if (cmd->argc == 2)
            status = atoi(cmd->argv[1]);

        printf("Goodbye!\n");
        exit(status);
    }

    return -1;
}
