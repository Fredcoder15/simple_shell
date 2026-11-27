
#include "main.h"
#include <sys/wait.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
#include <stdio.h>

/**
 * execute_command - Executes an external command
 * @argv: Command and its arguments
 * @prog_name: Name of the shell program
 * @envp: Environment variables
 *
 * Return: Exit status of the executed command
 */
int execute_command(char *argv[], char *prog_name, char **envp)
{
    char *command_path;
    pid_t pid;
    int status;

    if (argv == NULL || argv[0] == NULL)
        return (0);

    /* Locate the executable before creating a child process. */
    command_path = find_path(argv[0]);

    if (command_path == NULL)
    {
        fprintf(stderr, "%s: %s: not found\n", prog_name, argv[0]);
        return (127);
    }

    /* Create a child process to execute the external program. */
    pid = fork();

    if (pid == -1)
    {
        perror(prog_name);
        free(command_path);
        return (1);
    }

    if (pid == 0)
    {
        /* Replace the child process with the requested program. */
        execve(command_path, argv, envp);

        /* Reaching this point means execve() failed. */
        fprintf(stderr, "%s: %s\n", prog_name, strerror(errno));
        free(command_path);
        _exit(127);
    }

    /* The parent waits until the child process finishes. */
    while (waitpid(pid, &status, 0) == -1)
    {
        if (errno != EINTR)
        {
            perror(prog_name);
            free(command_path);
            return (1);
        }
    }

    /* The parent no longer needs the allocated executable path. */
    free(command_path);

    if (WIFEXITED(status))
        return (WEXITSTATUS(status));

    if (WIFSIGNALED(status))
        return (128 + WTERMSIG(status));

    return (1);
}
