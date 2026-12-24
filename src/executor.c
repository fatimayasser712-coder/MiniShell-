
#include "shell.h"

#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>


char *expand_variables(const char *input)
{
    if (input == NULL)
        return NULL;

    size_t capacity = strlen(input) + 1;
    size_t length = 0;

    char *result = malloc(capacity);

    if (result == NULL)
        return NULL;

    for (size_t i = 0; input[i] != '\0';)
    {
        if (input[i] == '$' &&
            (input[i + 1] == '_' ||
             (input[i + 1] >= 'A' && input[i + 1] <= 'Z') ||
             (input[i + 1] >= 'a' && input[i + 1] <= 'z')))
        {
            size_t start = i + 1;
            size_t end = start;

            while (input[end] == '_' ||
                   (input[end] >= 'A' && input[end] <= 'Z') ||
                   (input[end] >= 'a' && input[end] <= 'z') ||
                   (input[end] >= '0' && input[end] <= '9'))
            {
                end++;
            }

            size_t name_length = end - start;
            char *name = malloc(name_length + 1);

            if (name == NULL)
            {
                free(result);
                return NULL;
            }

            memcpy(name, input + start, name_length);
            name[name_length] = '\0';

            const char *value = getenv(name);
            free(name);

            if (value == NULL)
                value = "";

            size_t value_length = strlen(value);

            while (length + value_length + 1 > capacity)
            {
                capacity *= 2;

                char *new_result = realloc(result, capacity);

                if (new_result == NULL)
                {
                    free(result);
                    return NULL;
                }

                result = new_result;
            }

            memcpy(result + length, value, value_length);
            length += value_length;
            i = end;
        }
        else
        {
            if (length + 2 > capacity)
            {
                capacity *= 2;

                char *new_result = realloc(result, capacity);

                if (new_result == NULL)
                {
                    free(result);
                    return NULL;
                }

                result = new_result;
            }

            result[length++] = input[i++];
        }
    }

    result[length] = '\0';

    return result;
}


Command *create_command(void)
{
    Command *cmd = malloc(sizeof(Command));

    if (cmd == NULL)
        return NULL;

    cmd->argc = 0;
    cmd->capacity = 4;
    cmd->argv = malloc(cmd->capacity * sizeof(char *));
    cmd->input_file = NULL;
    cmd->output_file = NULL;
    cmd->append_output = 0;

    if (cmd->argv == NULL)
    {
        free(cmd);
        return NULL;
    }

    return cmd;
}

void add_argument(Command *cmd, char *argument)
{
    if (cmd == NULL || argument == NULL)
        return;

    if (cmd->argc + 1 >= cmd->capacity)
    {
        int new_capacity = cmd->capacity * 2;
        char **new_argv = realloc(
            cmd->argv,
            new_capacity * sizeof(char *)
        );

        if (new_argv == NULL)
        {
            perror("realloc");
            exit(EXIT_FAILURE);
        }

        cmd->argv = new_argv;
        cmd->capacity = new_capacity;
    }

    cmd->argv[cmd->argc] = expand_variables(argument);

    if (cmd->argv[cmd->argc] == NULL)
    {
        perror("strdup");
        exit(EXIT_FAILURE);
    }

    cmd->argc++;
    cmd->argv[cmd->argc] = NULL;
}

void free_command(Command *cmd)
{
    if (cmd == NULL)
        return;

    for (int i = 0; i < cmd->argc; i++)
        free(cmd->argv[i]);

    free(cmd->argv);
    free(cmd->input_file);
    free(cmd->output_file);
    free(cmd);
}

void free_pipeline(Pipeline *pipeline)
{
    if (pipeline == NULL)
        return;

    free_command(pipeline->left);
    free_command(pipeline->right);
    free(pipeline);
}

static int apply_redirections(Command *cmd)
{
    if (cmd->input_file != NULL)
    {
        int fd = open(cmd->input_file, O_RDONLY);

        if (fd == -1)
        {
            perror(cmd->input_file);
            return -1;
        }

        if (dup2(fd, STDIN_FILENO) == -1)
        {
            perror("dup2");
            close(fd);
            return -1;
        }

        close(fd);
    }

    if (cmd->output_file != NULL)
    {
        int flags = O_WRONLY | O_CREAT;

        if (cmd->append_output)
            flags |= O_APPEND;
        else
            flags |= O_TRUNC;

        int fd = open(cmd->output_file, flags, 0644);

        if (fd == -1)
        {
            perror(cmd->output_file);
            return -1;
        }

        if (dup2(fd, STDOUT_FILENO) == -1)
        {
            perror("dup2");
            close(fd);
            return -1;
        }

        close(fd);
    }

    return 0;
}

static void execute_child(Command *cmd)
{
    if (apply_redirections(cmd) == -1)
        _exit(EXIT_FAILURE);

    int result = execute_builtin(cmd);

    if (result != -1)
        _exit(result);

    execvp(cmd->argv[0], cmd->argv);

    perror(cmd->argv[0]);
    _exit(127);
}

void execute_pipeline(Pipeline *pipeline)
{
    if (pipeline == NULL || pipeline->left == NULL)
        return;

    Command *left = pipeline->left;

    if (left->argc == 0)
        return;

    if (pipeline->right == NULL &&
        left->input_file == NULL &&
        left->output_file == NULL)
    {
        int result = execute_builtin(left);

        if (result != -1)
            return;
    }

    if (pipeline->right == NULL)
    {
        pid_t pid = fork();

        if (pid == -1)
        {
            perror("fork");
            return;
        }

        if (pid == 0)
            execute_child(left);

        int status;
        waitpid(pid, &status, 0);
        return;
    }

    Command *right = pipeline->right;

    if (right->argc == 0)
    {
        fprintf(stderr, "Invalid pipeline.\n");
        return;
    }

    int pipefd[2];

    if (pipe(pipefd) == -1)
    {
        perror("pipe");
        return;
    }

    pid_t first_pid = fork();

    if (first_pid == -1)
    {
        perror("fork");
        close(pipefd[0]);
        close(pipefd[1]);
        return;
    }

    if (first_pid == 0)
    {
        close(pipefd[0]);

        if (dup2(pipefd[1], STDOUT_FILENO) == -1)
        {
            perror("dup2");
            _exit(EXIT_FAILURE);
        }

        close(pipefd[1]);
        execute_child(left);
    }

    pid_t second_pid = fork();

    if (second_pid == -1)
    {
        perror("fork");
        close(pipefd[0]);
        close(pipefd[1]);
        waitpid(first_pid, NULL, 0);
        return;
    }

    if (second_pid == 0)
    {
        close(pipefd[1]);

        if (dup2(pipefd[0], STDIN_FILENO) == -1)
        {
            perror("dup2");
            _exit(EXIT_FAILURE);
        }

        close(pipefd[0]);
        execute_child(right);
    }

    close(pipefd[0]);
    close(pipefd[1]);

    waitpid(first_pid, NULL, 0);
    waitpid(second_pid, NULL, 0);
}
