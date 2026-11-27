
#include "main.h"
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/**
 * replace_variables - Replaces special shell variables
 * @command: Original command string
 * @status: Exit status of the previous command
 *
 * Return: Newly allocated expanded command, or NULL on failure
 */
char *replace_variables(char *command, int status)
{
    char *new_command;
    int pid;
    size_t new_size;
    char status_str[12];
    char pid_str[20];
    size_t i;
    size_t j;
    size_t k;

    pid = (int)getpid();

    /* Convert the status and process ID into strings. */
    snprintf(status_str, sizeof(status_str), "%d", status);
    snprintf(pid_str, sizeof(pid_str), "%d", pid);

    /* Calculate the memory required for the expanded command. */
    new_size = strlen(command) + 1;

    for (i = 0; command[i] != '\0'; i++)
    {
        if (command[i] == '$' &&
            (command[i + 1] == '?' || command[i + 1] == '$'))
        {
            new_size -= 2;

            if (command[i + 1] == '?')
                new_size += strlen(status_str);
            else
                new_size += strlen(pid_str);

            i++;
        }
    }

    new_command = malloc(new_size);
    if (new_command == NULL)
        return (NULL);

    /* Build the expanded command. */
    i = 0;
    j = 0;

    while (command[i] != '\0')
    {
        if (command[i] == '$' && command[i + 1] == '?')
        {
            k = 0;

            while (status_str[k] != '\0')
                new_command[j++] = status_str[k++];

            i += 2;
        }
        else if (command[i] == '$' && command[i + 1] == '$')
        {
            k = 0;

            while (pid_str[k] != '\0')
                new_command[j++] = pid_str[k++];

            i += 2;
        }
        else
        {
            new_command[j++] = command[i++];
        }
    }

    new_command[j] = '\0';

    return (new_command);
}
