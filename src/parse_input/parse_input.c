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

int analyse_input(char ***args_array, env_variables_t env_variables, int *fds)
{
    for (int i = 0; (*args_array)[i]; i++) {
        if (handle_redirections(i, args_array, env_variables, fds))
            break;
    }
}

int handle_input(char **args, env_variables_t env_variab)
{
    char **args_array = my_str_to_word_array_new(*args, " \t");
    int fds[2] = {STDIN_FILENO, STDOUT_FILENO};

    free(*args);
    *args = NULL;
    if (analyse_input(&args_array, env_variab, fds))
        ;
    return my_exec(args_array, env_variab, fds);
}
