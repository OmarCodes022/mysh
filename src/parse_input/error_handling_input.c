/*
** EPITECH PROJECT, 2025
** error_handling_input.c
** File description:
** error_handling_input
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

void free_struct(commands_t *commands)
{
    commands_t *tmp;

    while (commands) {
        tmp = commands;
        commands = commands->next;
        free(tmp);
    }
}

void free_arrays_in_struct(commands_t *commands)
{
    commands_t *head = commands;

    while (head) {
        free_array(head->array);
        head = head->next;
    }
}

int invalid_input(commands_t *commands)
{
    commands_t *head = commands;

    while (head) {
        if (head->next && head->redirections == PIPE
                && (!head->next->array[0] || !head->array[0])) {
            write(2, "Invalid null command.\n", 22);
            free_arrays_in_struct(commands);
            free_struct(commands);
            return 1;
        }
        head = head->next;
    }
    return 0;
}
