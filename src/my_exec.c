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

static int handle_segv(int status)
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

//handle_executable(arg, *env_variab.env);
void handle_command(char **arg, env_variables_t env_variab)
{
    handle_bin_commands(arg, *env_variab.env);
}

int my_exec(char **args, env_variables_t env_variab)
{
    static int status;
    pid_t child;
    char **arg = my_str_to_word_array(*args);

    free(*args);
    *args = NULL;
    if (arg == NULL || handle_builtins(arg, env_variab, &status))
        return status;
    child = fork();
    if (child == 0) {
        handle_command(arg, env_variab);
    } else {
        free_array(arg);
        waitpid(child, &status, 0);
        if (!handle_segv(status))
            status = WEXITSTATUS(status);
        return status;
    }
}
