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
    if (invalid_input(commands))
        return 1;
    head = commands;
    while (head) {
        status = my_exec(head, env_variab);
        head = head->next;
    }
    free_nodes_linked_list(commands);
    return status;
}
