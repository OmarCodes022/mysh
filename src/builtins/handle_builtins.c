/*
** EPITECH PROJECT, 2025
** handle_builtins.c
** File description:
** a file for all the implementation of the builtins functions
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
#include <ctype.h>
#include <mystd.h>


int handle_exit(char **arg, env_variables_t env_variab, int status)
{
    int return_code;

    if (arg[1] != NULL) {
        return_code = my_getnbr(arg[1]);
    } else {
        return_code = status;
    }
    free(*env_variab.HOME);
    free(*env_variab.OLDPWD);
    free_array(*env_variab.env);
    free_array(arg);
    exit(return_code);
}

int handle_builtins(char **arg, env_variables_t env_variab, int *status)
{
    builtin_commands_t commands[] = {
        {"cd", &handle_cd},
        {"setenv", &handle_setenv},
        {"unsetenv", &handle_unsetenv}
    };

    if (my_strcmp("exit", arg[0]) == 0)
        handle_exit(arg, env_variab, *status);
    for (int i = 0; i < (sizeof(commands) / sizeof(commands[0])); i++) {
        if (my_strcmp(arg[0], commands[i].command) == 0) {
            *status = commands[i].handle_the_builtin(arg, env_variab);
            free_array(arg);
            return 1;
        }
    }
    return 0;
}
