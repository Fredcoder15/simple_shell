
#include "main.h"
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>

#define BUFFER_SIZE 1024

/**
 * my_getline - Reads one line from a file descriptor
 * @fd: File descriptor to read from
 *
 * Return: Allocated input line, or NULL on EOF or error
 */
char *my_getline(int fd)
{
    char *line;
    static char buffer[BUFFER_SIZE];
    static ssize_t size;
    static size_t position;
    char *new_line;
    int i;
    int capacity;

    i = 0;
    capacity = 128;

    line = malloc(capacity);
    if (line == NULL)
        return (NULL);

    while (1)
    {
        if (position >= (size_t)size)
        {
            size = read(fd, buffer, BUFFER_SIZE);
            position = 0;

            if (size == -1)
            {
                if (errno == EINTR)
                    continue;

                perror("read");
                free(line);
                return (NULL);
            }

            if (size == 0)
            {
                if (i == 0)
                {
                    free(line);
                    return (NULL);
                }

                line[i] = '\0';
                return (line);
            }
        }

        line[i] = buffer[position];
        position++;
        i++;

        /* End the input line when a newline character is encountered. */
        if (line[i - 1] == '\n')
        {
            line[i - 1] = '\0';
            return (line);
        }

        /* Increase capacity before the next character can exceed the buffer. */
        if (i + 1 >= capacity)
        {
            capacity *= 2;
            new_line = realloc(line, capacity);

            if (new_line == NULL)
            {
                free(line);
                return (NULL);
            }

            line = new_line;
        }
    }
}

/**
 * next_conditional_command - Extracts the next command and its operator
 * @line: Pointer to the remaining command string
 * @operator: Stores the operator following the extracted command
 *
 * Return: Extracted command, or NULL when no commands remain
 */
char *next_conditional_command(char **line, int *operator)
{
    char *start;
    char *current;

    if (*line == NULL)
        return (NULL);

    start = *line;
    current = start;

    while (*current != '\0')
    {
        if (*current == ';')
        {
            *current = '\0';
            *line = current + 1;
            *operator = OP_SEMICOLON;
            return (start);
        }

        if (*current == '&' && *(current + 1) == '&')
        {
            *current = '\0';
            *(current + 1) = '\0';
            *line = current + 2;
            *operator = OP_AND;
            return (start);
        }

        if (*current == '|' && *(current + 1) == '|')
        {
            *current = '\0';
            *(current + 1) = '\0';
            *line = current + 2;
            *operator = OP_OR;
            return (start);
        }

        current++;
    }

    *line = NULL;
    *operator = OP_NONE;

    return (start);
}
