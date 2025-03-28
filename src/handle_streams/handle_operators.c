/*
** EPITECH PROJECT, 2025
** handle_operators.c
** File description:
** handle_operators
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
#include <mysh.h>
#include <myint.h>
#include <string.h>
#include <stdbool.h>


void setup_pipes(commands_t *commands)
{
    if (commands->next && commands->operators == PIPE) {
        pipe(commands->fds);
    }
}

void handle_and_if(commands_t *commands,
    env_variables_t env_variab, int status)
{
    if (commands->prev && commands->prev->operators == AND_IF) {
        if (status != 0) {
            clean_child_when_error(commands, env_variab);
            exit(1);
        }
    }
}

void handle_or_if(commands_t *commands, env_variables_t env_variab, int status)
{
    if (commands->prev && commands->prev->operators == OR_IF) {
        if (status == 0) {
            clean_child_when_error(commands, env_variab);
            exit(1);
        }
    }
}

void semi_coulmn(commands_t *commands, env_variables_t env_variab)
{
    if ((commands->prev && commands->prev->operators == SEMI_COLUMN) ||
        (commands->operators == SEMI_COLUMN)) {
        if (!commands->array[0]) {
            clean_child_when_error(commands, env_variab);
            exit(1);
        }
    }
}
