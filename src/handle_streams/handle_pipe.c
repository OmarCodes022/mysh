/*
** EPITECH PROJECT, 2025
** handle_pipe.c
** File description:
** handle_pipe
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

void backup_fds(int *tmp_in, int *tmp_out, commands_t *commands)
{
    if (commands->prev && commands->prev->operators == PIPE)
        *tmp_in = dup(STDIN_FILENO);
    if (commands->next && commands->operators == PIPE)
        *tmp_out = dup(STDOUT_FILENO);
}

void setup_pipes(commands_t *commands)
{
    if (commands->next && commands->operators == PIPE) {
        pipe(commands->fds);
    }
}

void redirect_streams(commands_t *commands, env_variables_t env_variab)
{
    if (commands->prev && commands->prev->operators == PIPE) {
        dup2(commands->prev->fds[0], STDIN_FILENO);
        close(commands->prev->fds[0]);
    }
    if (commands->next && commands->operators == PIPE) {
        dup2(commands->fds[1], STDOUT_FILENO);
        close(commands->fds[1]);
    }
}

void restore_fds(int tmp_in, int tmp_out, commands_t *commands)
{
    if (commands->prev && commands->prev->operators == PIPE) {
        close(commands->prev->fds[0]);
        dup2(tmp_in, STDIN_FILENO);
        close(tmp_in);
    }
    if (commands->next && commands->operators == PIPE) {
        close(commands->fds[1]);
        dup2(tmp_out, STDOUT_FILENO);
        close(tmp_out);
    }
}
