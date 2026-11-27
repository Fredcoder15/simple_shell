
#include "main.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/**
 * find_path - Finds the executable path of a command
 * @command: Command whose executable path is needed
 *
 * Return: Full executable path, or NULL if not found
 */
char *find_path(char *command)
{
    char *directory;
    char *full_path;
    char *path;
    char *path_copy;
    char *path_start;

    if (command == NULL || *command == '\0')
        return (NULL);

    /* A command containing '/' already specifies its location. */
    if (strchr(command, '/') != NULL)
    {
        if (access(command, X_OK) == 0)
            return (strdup(command));

        return (NULL);
    }

    path = getenv("PATH");
    if (path == NULL)
        return (NULL);

    /* Work on a copy because next_directory() modifies the string. */
    path_copy = strdup(path);
    if (path_copy == NULL)
        return (NULL);

    path_start = path_copy;
    directory = next_directory(&path_copy);

    while (directory != NULL)
    {
        /* An empty PATH entry represents the current directory. */
        if (*directory == '\0')
        {
            full_path = strdup(command);
        }
        else
        {
            full_path = malloc(strlen(directory) + strlen(command) + 2);

            if (full_path != NULL)
                sprintf(full_path, "%s/%s", directory, command);
        }

        if (full_path == NULL)
        {
            free(path_start);
            return (NULL);
        }

        if (access(full_path, X_OK) == 0)
        {
            free(path_start);
            return (full_path);
        }

        free(full_path);
        directory = next_directory(&path_copy);
    }

    free(path_start);
    return (NULL);
}
