
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include "main.h"

/**
 * main - Entry point of the shell program
 * @argc: Number of command-line arguments
 * @argv: Array of command-line arguments
 * @envp: Array of environment variables
 *
 * Return: 0 on success, 1 on failure
 */
int main(int argc, char *argv[], char **envp)
{
    int fd;

    fd = STDIN_FILENO;

    if (argc == 2)
    {
        fd = open(argv[1], O_RDONLY);
        if (fd == -1)
        {
            perror(argv[1]);
            return (1);
        }
    }

    shell_loop(argv[0], envp, fd);

    if (argc == 2 && close(fd) == -1)
    {
        perror(argv[1]);
        return (1);
    }

    return (0);
}
