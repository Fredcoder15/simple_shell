
#include "main.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * save_alias - Creates a new alias or updates an existing one
 * @alias_list: Pointer to the head of the alias list
 * @name: Name of the alias
 * @value: Command associated with the alias
 */
void save_alias(alias_t **alias_list, char *name, char *value)
{
    alias_t *new_alias;
    alias_t *current;
    char *new_value;

    current = find_alias(*alias_list, name);

    if (current != NULL)
    {
        /* Allocate the replacement before releasing the old value. */
        new_value = strdup(value);

        if (new_value == NULL)
            return;

        free(current->value);
        current->value = new_value;
        return;
    }

    new_alias = malloc(sizeof(alias_t));
    if (new_alias == NULL)
        return;

    new_alias->name = strdup(name);
    new_alias->value = strdup(value);

    if (new_alias->name == NULL || new_alias->value == NULL)
    {
        free(new_alias->name);
        free(new_alias->value);
        free(new_alias);
        return;
    }

    /* Insert the new alias at the beginning of the linked list. */
    new_alias->next = *alias_list;
    *alias_list = new_alias;
}

/**
 * handle_alias - Handles alias definitions and lookups
 * @command: Alias command entered by the user
 * @alias_list: Pointer to the head of the alias list
 */
void handle_alias(char *command, alias_t **alias_list)
{
    char *current;
    char *name;
    char *value;
    alias_t *found;

    current = command;

    /* Skip the alias keyword. */
    while (*current != '\0' && *current != ' ')
        current++;

    /* Skip spaces between alias and its argument. */
    while (*current == ' ')
        current++;

    if (*current == '\0')
    {
        print_aliases(*alias_list);
        return;
    }

    name = current;

    /* Find the end of the alias name or the assignment operator. */
    while (*current != '\0' && *current != '=' &&
           *current != ' ')
        current++;

    if (*current != '=')
    {
        if (*current == ' ')
            *current = '\0';

        found = find_alias(*alias_list, name);

        if (found != NULL)
            printf("%s='%s'\n", found->name, found->value);

        return;
    }

    *current = '\0';
    current++;

    /* Allow spaces before the alias value. */
    while (*current == ' ')
        current++;

    /* Remove an optional opening single quote. */
    if (*current == '\'')
        current++;

    value = current;

    /* Stop at the closing single quote or the end of the command. */
    while (*current != '\0' && *current != '\'')
        current++;

    *current = '\0';

    if (*name != '\0')
        save_alias(alias_list, name, value);
}

/**
 * find_alias - Searches for an alias by name
 * @alias_list: Head of the alias list
 * @name: Alias name to find
 *
 * Return: Pointer to the matching alias, or NULL
 */
alias_t *find_alias(alias_t *alias_list, char *name)
{
    while (alias_list != NULL)
    {
        if (strcmp(alias_list->name, name) == 0)
            return (alias_list);

        alias_list = alias_list->next;
    }

    return (NULL);
}

/**
 * print_aliases - Prints all stored aliases
 * @alias_list: Head of the alias list
 */
void print_aliases(alias_t *alias_list)
{
    while (alias_list != NULL)
    {
        printf("%s='%s'\n", alias_list->name, alias_list->value);
        alias_list = alias_list->next;
    }
}
