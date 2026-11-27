
#include "main.h"
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

extern char **environ;

/**
 * shell_loop - Controls the main shell execution loop
 * @prog_name: Name of the shell program
 * @envp: Environment variables
 * @fd: File descriptor for command input
 */
void shell_loop(char *prog_name, char **envp, int fd)
{
    char *line;
    alias_t *alias_list = NULL;
    int interactive;

    interactive = isatty(fd);

    while (1)
    {
        if (interactive)
        {
            printf("%s", PROMPT);
            fflush(stdout);
        }

        line = my_getline(fd);

        if (line == NULL)
        {
            if (interactive)
                printf("\n");

            break;
        }

        process_commands(line, prog_name, envp, &alias_list);
        free(line);
    }
}

/**
 * process_commands - Processes commands from an input line
 * @line: Input command line
 * @prog_name: Name of the shell program
 * @envp: Environment variables
 * @alias_list: Pointer to the shell alias list
 */
void process_commands(char *line, char *prog_name, char **envp,
                      alias_t **alias_list)
{
    char *remaining;
    char *command;
    char *expanded_command;
    int operator;
    int status;
    int should_run;

    (void)envp;

    remaining = line;
    status = 0;
    should_run = 1;

    /* Remove comments before splitting the command line. */
    remove_comment(line);

    while ((command = next_conditional_command(&remaining,
                                                &operator)) != NULL)
    {
        if (should_run)
        {
            /* Expand variables using the previous command's status. */
            expanded_command = replace_variables(command, status);

            if (expanded_command == NULL)
            {
                status = 1;
            }
            else
            {
                /* Use the current environment, including recent changes. */
                status = process_command(expanded_command, prog_name,
                                         environ, alias_list);

                free(expanded_command);
            }
        }

        /* Determine whether the next command should execute. */
        if (operator == OP_AND)
            should_run = (status == 0);
        else if (operator == OP_OR)
            should_run = (status != 0);
        else
            should_run = 1;
    }
}
