/*
** EPITECH PROJECT, 2025
** print_linked_list.c
** File description:
** print_linked_list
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

    my_printf("  ");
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

    my_printf("  ");
    if (type >= 0 && type < max)
        my_printf("Redirection: %s\n", labels[type]);
    else
        my_printf("Redirection: UNKNOWN\n");
}

static void print_redirection_info(commands_t *cmd)
{
    if (cmd->input_redir != REDIR_NONE) {
        my_printf("  Input File: %s\n", cmd->input_file ?
            cmd->input_file : "(null)");
        print_redirection(cmd->input_redir);
    }
    if (cmd->output_redir != REDIR_NONE) {
        my_printf("  Output File: %s\n", cmd->output_file ?
            cmd->output_file : "(null)");
        print_redirection(cmd->output_redir);
    }
}

void display_cmd_list(commands_t *head)
{
    int i = 1;

    for (commands_t *cmd = head; cmd; cmd = cmd->next) {
        my_printf("Command %d:\n", i);
        for (int j = 0; cmd->array[j]; j++)
            my_printf("  Arg[%d]: %s\n", j, cmd->array[j]);
        print_redirection_info(cmd);
        if (cmd->operators != NONE)
            print_operator(cmd->operators);
        my_printf("\n");
        i++;
    }
}
