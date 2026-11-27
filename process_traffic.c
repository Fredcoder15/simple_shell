
#include "main.h"
#include <stdlib.h>
#include <string.h>

/**
 * process_command - Processes a command and selects its handler
 * @command: Command string to process
 * @prog_name: Name of the shell program
 * @envp: Environment variables
 * @alias_list: Pointer to the shell alias list
 *
 * Return: Exit status of the command
 */
int process_command(char *command, char *prog_name, char **envp,
                    alias_t **alias_list)
{
    char *argv[64];
    alias_t *found;
    char *expanded;
    int status;

    /* Ignore an empty command instead of trying to execute it. */
    if (*command == '\0')
    {
        return (0);
    }

    /*
     * Handle alias definitions before normal parsing because their values
     * may contain spaces and must be processed by handle_alias().
     */
    if (strncmp(command, "alias", 5) == 0 &&
        (command[5] == ' ' || command[5] == '\0'))
    {
        handle_alias(command, alias_list);
        return (0);
    }

    /* Split the command into its command name and arguments. */
    parse_command(command, argv);

    if (argv[0] == NULL)
    {
        return (0);
    }

    /* Built-ins are handled by our shell instead of execve(). */
    if (strcmp(argv[0], "exit") == 0)
    {
        handle_exit(argv);
        return (0);
    }

    if (strcmp(argv[0], "setenv") == 0)
    {
        return (handle_setenv(argv, prog_name));
    }

    if (strcmp(argv[0], "unsetenv") == 0)
    {
        return (handle_unsetenv(argv, prog_name));
    }

    if (strcmp(argv[0], "cd") == 0)
    {
        return (handle_cd(argv, prog_name));
    }

    if (strcmp(argv[0], "env") == 0)
    {
        print_env(envp);
        return (0);
    }

    /* Look for an alias matching the command name. */
    found = find_alias(*alias_list, argv[0]);

    if (found != NULL)
    {
        /*
         * Copy the alias value so parsing does not modify the original
         * value stored in the alias linked list.
         */
        expanded = strdup(found->value);

        if (expanded == NULL)
        {
            return (1);
        }

        /* Process the alias value as another command. */
        status = process_command(expanded, prog_name, envp, alias_list);

        free(expanded);

        return (status);
    }

    /* No built-in or alias matched, so execute an external program. */
    return (execute_command(argv, prog_name, envp));
}
