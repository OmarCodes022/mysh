/*
** EPITECH PROJECT, 2025
** handle_redirections.c
** File description:
** handle_redirections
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

void backup_fds(int *tmp_in, int *tmp_out, commands_t *commands)
{
    if (commands->prev)
        *tmp_in = dup(STDIN_FILENO);
    if (commands->next)
        *tmp_out = dup(STDOUT_FILENO);
}

void setup_pipes(commands_t *commands)
{
    if (commands->next)
        pipe(commands->fds);
}

void redirect_streams(commands_t *commands)
{
    if (commands->prev) {
        dup2(commands->prev->fds[0], STDIN_FILENO);
        close(commands->prev->fds[0]);
    }
    if (commands->next) {
        dup2(commands->fds[1], STDOUT_FILENO);
        close(commands->fds[1]);
    }
}

void restore_fds(int tmp_in, int tmp_out, commands_t *commands)
{
    if (commands->prev && tmp_in != -1) {
        close(commands->prev->fds[0]);
        dup2(tmp_in, STDIN_FILENO);
        close(tmp_in);
    }
    if (commands->next && tmp_out != -1) {
        close(commands->fds[1]);
        dup2(tmp_out, STDOUT_FILENO);
        close(tmp_out);
    }
}
