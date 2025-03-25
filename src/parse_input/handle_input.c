/*
** EPITECH PROJECT, 2025
** parce_input.c
** File description:
** parse_input
*/

#include <stdlib.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/signal.h>
#include <sys/wait.h>
#include <mystring.h>
#include <myio.h>
#include <sys/stat.h>
#include <minishell1.h>
#include <myint.h>
#include <string.h>


static void print_operator(operators_t type)
{
    const char *labels[] = {"NONE", "PIPE", "AND_IF", "OR_IF", "SEMI_COLUMN"};
    int max = sizeof(labels) / sizeof(labels[0]);

    if (type >= 0 && type < max)
        my_printf("Operator: %s\n", labels[type]);
    else
        my_printf("Operator: UNKNOWN\n");
}

static void print_redirection(redirections_t type)
{
    const char *labels[] = {
        "REDIR_NONE", "REDIR_OUT", "REDIR_APPEND", "REDIR_IN",
        "REDIR_HERE_DOC", "REDIR_OUT_FORCE", "REDIR_OUT_ERR",
        "REDIR_IN_DUP", "REDIR_HERE_STR"
    };
    int max = sizeof(labels) / sizeof(labels[0]);

    if (type >= 0 && type < max)
        my_printf("Redirection: %s\n", labels[type]);
    else
        my_printf("Redirection: UNKNOWN\n");
}

void display_cmd_list(commands_t *head)
{
    int index = 1;
    commands_t *current = head;

    while (current) {
        my_printf("Command %d:\n", index++);
        for (int i = 0; current->array && current->array[i]; i++)
            my_printf("  Arg[%d]: %s\n", i, current->array[i]);
        if (current->redirect_file)
            my_printf("  Redirect File: %s\n", current->redirect_file);
        print_operator(current->operators);
        print_redirection(current->redirections);
        my_printf("\n");
        current = current->next;
    }
}

//display_list(args_array);
//display_cmd_list(commands);
//return 0;
int handle_input(char **args, env_variables_t env_variab)
{
    static int status;
    commands_t *commands;
    commands_t *head;
    char **args_array = tokenize_input(args);

    if (!args_array)
        return status;
    commands = populate_cmds_linked_list(args_array);
    display_cmd_list(commands);
    return 0;
    if (invalid_input(commands))
        return 1;
    head = commands;
    while (head) {
        status = my_exec(head, env_variab);
        head = head->next;
    }
    free_struct(commands);
    return status;
}
