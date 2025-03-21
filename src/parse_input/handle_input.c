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


static void display_cmd_list(commands_t *head)
{
    commands_t *current = head;
    int index = 1;

    while (current) {
        my_printf("Command %d: ", index++);
        for (int i = 0; current->array[i]; i++)
            my_printf("%s ", current->array[i]);
        if (current->next)
            my_printf("has next\n");
        if (current->prev)
            my_printf("has prev\n");
        if (current->redirections == PIPE)
            my_printf("PIPE\n");
        if (current->redirections == SEMI_COLUMN)
            my_printf("SEMI_COLUMN\n");
        if (current->redirections == NONE)
            my_printf("NONE\n");
        my_printf("\n");
        current = current->next;
    }
}

//display_list(args_array);
//display_cmd_list(commands);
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
    free_struct(commands);
    return status;
}
