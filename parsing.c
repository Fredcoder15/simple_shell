#include <stddef.h>
#include "main.h"

/**
 * parse_command - Splits a command into arguments
 * @command: Command string to split
 * @argv: Array that stores pointers to the arguments
 *
 * Return: Number of arguments stored
 */
int parse_command(char *command, char *argv[])
{
    int i;
    int argc;

    i = 0;
    argc = 0;

    while (command[i] != '\0')
    {
        /* Skip spaces and tabs before each argument. */
        while (command[i] == ' ' || command[i] == '\t')
            i++;

        if (command[i] == '\0')
            break;

        /* Store the beginning of the next argument. */
        if (argc >= 63)
            break;

        argv[argc] = &command[i];

        /* Find the end of this argument. */
        while (command[i] != '\0' &&
               command[i] != ' ' && command[i] != '\t')
            i++;

        /* Terminate the argument so it becomes a separate string. */
        if (command[i] != '\0')
        {
            command[i] = '\0';
            i++;
        }

        argc++;
    }

    /* execve() requires the argument array to end with NULL. */
    argv[argc] = NULL;

    return (argc);
}

/**
 * next_directory - Extracts the next directory from PATH
 * @path: Pointer to the remaining PATH string
 *
 * Return: Pointer to the extracted directory, or NULL
 */
char *next_directory(char **path)
{
    char *start;
    char *current;

    if (*path == NULL)
        return (NULL);

    start = *path;
    current = start;

    /* Find the next colon or the end of the PATH string. */
    while (*current != '\0' && *current != ':')
        current++;

    if (*current == ':')
    {
        *current = '\0';
        *path = current + 1;
    }
    else
    {
        *path = NULL;
    }

    return (start);
}
