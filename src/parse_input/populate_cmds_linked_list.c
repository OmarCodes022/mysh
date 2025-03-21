/*
** EPITECH PROJECT, 2025
** populate_cmds_linkded_list.c
** File description:
** populate_cmds_linked_list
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


redirections_t check_redir(char *rediretion)
{
    if (!rediretion) {
        return NONE;
    }
    if (*rediretion == '|') {
        return PIPE;
    }
    if (*rediretion == ';')
        return SEMI_COLUMN;
    return NONE;
}

commands_t *create_node(char **command, char *redirection)
{
    commands_t *new_node = malloc(sizeof(commands_t));

    new_node->redirections = check_redir(redirection);
    new_node->array = command;
    new_node->prev = NULL;
    new_node->next = NULL;
    return new_node;
}

void add_node_to_list(commands_t **head, commands_t **current,
    commands_t *new_node)
{
    if (!*head) {
        *head = new_node;
    } else {
        (*current)->next = new_node;
        new_node->prev = *current;
    }
    *current = new_node;
}

char **copy_command_args(char **args_array, int start, int count)
{
    char **command = malloc((count + 1) * sizeof(char *));

    for (int i = 0; i < count; i++) {
        command[i] = my_strdup(args_array[start + i]);
    }
    command[count] = NULL;
    return command;
}

commands_t *populate_cmds_linked_list(char **args_array)
{
    commands_t *head = NULL;
    commands_t *current = NULL;
    int cmd_start = 0;
    int single_cmd_arg_id = 0;
    char **cmd;
    int num_args = array_size(args_array);

    for (int i = 0; i <= num_args; i++) {
        if (args_array[i] == NULL || check_redir(args_array[i]) != NONE) {
            cmd = copy_command_args(args_array, cmd_start, single_cmd_arg_id);
            add_node_to_list(&head, &current, create_node(cmd, args_array[i]));
            cmd_start = i + 1;
            single_cmd_arg_id = 0;
        } else {
            single_cmd_arg_id++;
        }
    }
    free_array(args_array);
    return head;
}
