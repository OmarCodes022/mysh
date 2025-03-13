/*
** EPITECH PROJECT, 2025
** my_exec.c
** File description:
** my_exec functions for my minishell 1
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

int handle_segv(int status)
{
    if (WIFSIGNALED(status)) {
        if (WTERMSIG(status) != SIGSEGV)
            return 0;
        if (WCOREDUMP(status)) {
            write(2, "Segmentation fault (core dumped)\n", 33);
        } else {
            write(2, "Segmentation fault\n", 19);
        }
        return 1;
    }
}

int my_exec(commands_t *commands, env_variables_t env_variab)
{
    static int status;
    pid_t child;
    int tmp_in;
    int tmp_out;

    backup_fds(&tmp_in, &tmp_out, commands);
    setup_pipes(commands);
    if (handle_builtins(commands->array, env_variab, &status))
        return status;
    child = fork();
    if (child == 0) {
        redirect_streams(commands);
        handle_command(commands->array, env_variab);
    } else {
        free_array(commands->array);
        waitpid(child, &status, 0);
        restore_fds(tmp_in, tmp_out, commands);
        status = !handle_segv(status) ? WEXITSTATUS(status) : status;
        return status;
    }
}
