/*
** EPITECH PROJECT, 2025
** setenv.c
** File description:
** custom built setenv for my  minishell1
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

#include <ctype.h>
#include <stdbool.h>

bool is_alphanum(const char *str)
{
    while (*str) {
        if (!isalnum(*str) && *str != '_')
            return false;
        str++;
    }
    return true;
}

int error_handling_setenv(char **arg)
{
    if (!isalpha(arg[1][0]) && arg[1][0] != '_') {
        write(2, "setenv: Variable name must begin with a letter.\n", 48);
        return 1;
    }
    if (!is_alphanum(arg[1])) {
        write(2, "setenv: Variable name must contain ", 35);
        write(2, "alphanumeric characters.\n", 25);
        return 1;
    }
    if (arg[2] != NULL && arg[3] != NULL) {
        write(STDERR_FILENO, "setenv: Too many arguments.\n", 28);
        return 1;
    }
    return 0;
}

int setenv_existent_variab(char **env, int i, char **arg)
{
    free((env)[i]);
    (env)[i] = NULL;
    (env)[i] = my_strdup(arg[1]);
    my_str_cat_new(&(env)[i], "=");
    my_str_cat_new(&(env)[i], arg[2]);
    return 0;
}

int setenv_new_variab(char ***env, char **arg)
{
    int env_lines = count_env_lines((*env));

    *env = my_realloc(*env, (env_lines + 2) * sizeof(char *),
        (env_lines) * sizeof(char *));
    (*env)[env_lines] = my_strdup(arg[1]);
    my_str_cat_new(&(*env)[env_lines], "=");
    my_str_cat_new(&(*env)[env_lines], arg[2]);
    (*env)[env_lines + 1] = NULL;
    return 0;
}

int handle_setenv(commands_t *commands, env_variables_t env_variab)
{
    if (commands->array[1] == NULL) {
        for (int i = 0; (*env_variab.env)[i]; i++)
            my_printf("%s\n", (*env_variab.env)[i]);
        return 0;
    }
    if (error_handling_setenv(commands->array)) {
        return 1;
    }
    for (int i = 0; (*env_variab.env)[i]; i++) {
        if (my_strncmp(commands->array[1], (*env_variab.env)[i],
            my_strlen(commands->array[1])) == 0)
            return setenv_existent_variab(*env_variab.env, i, commands->array);
    }
    return setenv_new_variab(env_variab.env, commands->array);
}
