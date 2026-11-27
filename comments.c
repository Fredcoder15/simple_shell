
#include "main.h"

/**
 * remove_comment - Removes comments from a command line
 * @line: Command line to process
 */
void remove_comment(char *line)
{
    int i;

    i = 0;

    while (line[i] != '\0')
    {
        if (line[i] == '#')
        {
            /* Terminate the command before the comment begins. */
            line[i] = '\0';
            break;
        }

        i++;
    }
}
