
#include "main.h"
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>

/**
 * print_env - Prints the current environment variables
 * @envp: Array of environment variables
 */
void print_env(char **envp)
{
    int j;

    if (envp == NULL)
        return;

    j = 0;

    while (envp[j] != NULL)
    {
        printf("%s\n", envp[j]);
        j++;
    }
}

/**
 * handle_exit - Exits the shell
 * @argv: Command arguments
 */
void handle_exit(char *argv[])
{
    int status;

    if (argv[1] == NULL)
        exit(0);

    status = atoi(argv[1]);
    exit(status);
}

/**
 * handle_setenv - Creates or updates an environment variable
 * @argv: Command arguments
 * @prog_name: Name of the shell program
 *
 * Return: 0 on success, 1 on failure
 */
int handle_setenv(char *argv[], char *prog_name)
{
    if (argv[1] == NULL || argv[2] == NULL)
    {
        fprintf(stderr, "%s: Usage: setenv VARIABLE VALUE\n", prog_name);
        return (1);
    }

    if (setenv(argv[1], argv[2], 1) == -1)
    {
        perror(prog_name);
        return (1);
    }

    return (0);
}

/**
 * handle_unsetenv - Removes an environment variable
 * @argv: Command arguments
 * @prog_name: Name of the shell program
 *
 * Return: 0 on success, 1 on failure
 */
int handle_unsetenv(char *argv[], char *prog_name)
{
    if (argv[1] == NULL)
    {
        fprintf(stderr, "%s: Usage: unsetenv VARIABLE\n", prog_name);
        return (1);
    }

    if (unsetenv(argv[1]) == -1)
    {
        perror(prog_name);
        return (1);
    }

    return (0);
}

/**
 * handle_cd - Changes the current working directory
 * @argv: Command arguments
 * @prog_name: Name of the shell program
 *
 * Return: 0 on success, 1 on failure
 */
int handle_cd(char *argv[], char *prog_name)
{
    char *directory;
    char *cwd;
    int print_directory;
    char buffer[1024];

    print_directory = 0;

    /* Save the current directory before changing it. */
    cwd = getcwd(buffer, sizeof(buffer));
    if (cwd == NULL)
    {
        perror(prog_name);
        return (1);
    }

    if (argv[1] == NULL)
    {
        directory = getenv("HOME");

        if (directory == NULL)
        {
            fprintf(stderr, "%s: HOME is not set\n", prog_name);
            return (1);
        }
    }
    else if (strcmp(argv[1], "-") == 0)
    {
        directory = getenv("OLDPWD");

        if (directory == NULL)
        {
            fprintf(stderr, "%s: OLDPWD is not set\n", prog_name);
            return (1);
        }

        print_directory = 1;
    }
    else
    {
        directory = argv[1];
    }

    /* Change directory before updating the environment. */
    if (chdir(directory) == -1)
    {
        fprintf(stderr, "%s: cd: %s: ", prog_name, directory);
        perror("");
        return (1);
    }

    if (setenv("OLDPWD", cwd, 1) == -1)
    {
        perror(prog_name);
        return (1);
    }

    cwd = getcwd(buffer, sizeof(buffer));
    if (cwd == NULL)
    {
        perror(prog_name);
        return (1);
    }

    if (setenv("PWD", cwd, 1) == -1)
    {
        perror(prog_name);
        return (1);
    }

    /* POSIX cd - displays the directory we switched to. */
    if (print_directory)
        printf("%s\n", cwd);

    return (0);
}
