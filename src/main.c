

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "shell.h"

extern int yyparse(void);

typedef struct yy_buffer_state *YY_BUFFER_STATE;

extern YY_BUFFER_STATE yy_scan_string(const char *str);
extern void yy_delete_buffer(YY_BUFFER_STATE buffer);

Pipeline *parsed_pipeline = NULL;

int main(void)
{
    char *line = NULL;
    size_t length = 0;
    ssize_t characters_read;

    int interactive = isatty(STDIN_FILENO);

    printf("Welcome to Mini Shell!\n");

    while (1)
    {

        if (interactive)
        {
            printf("minishell> ");
            fflush(stdout);
        }

        characters_read = getline(&line, &length, stdin);

        if (characters_read == -1)
        {
            if (interactive)
                printf("\n");

            break;
        }

        parsed_pipeline = NULL;

        YY_BUFFER_STATE buffer = yy_scan_string(line);

        if (buffer == NULL)
        {
            fprintf(stderr, "Error: Could not read command.\n");
            continue;
        }

        int parse_result = yyparse();

        yy_delete_buffer(buffer);

        if (parse_result == 0 && parsed_pipeline != NULL)
        {
            execute_pipeline(parsed_pipeline);
        }

        if (parsed_pipeline != NULL)
        {
            free_pipeline(parsed_pipeline);
            parsed_pipeline = NULL;
        }
    }

    free(line);

    printf("Goodbye!\n");

    return 0;
}
