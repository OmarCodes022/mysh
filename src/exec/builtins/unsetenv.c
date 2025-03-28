/*
** EPITECH PROJECT, 2025
** unsetenv.c
** File description:
** custom built unsetenv for my minishell1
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
#include <ctype.h>
#include <mystd.h>

char **decaler_les_variables(char **env, int i)
{
    int index = 0;
    int env_lines = array_size(env);
    char **res = malloc((env_lines) * sizeof(char *));

    for (int j = 0; (env)[j]; j++) {
        if (j == i)
            continue;
        res[index] = ((env)[j]);
        index++;
    }
    res[index] = NULL;
    free(env[i]);
    free(env);
    return res;
}

int helper_function_unsetenv(char **arg, env_variables_t env_variab, int y)
{
    int len = my_strlen(arg[y]);
    int env_lines = array_size(*env_variab.env);

    for (int i = 0; i < env_lines; i++) {
        if (my_strncmp((*env_variab.env)[i], arg[y], len) == 0 &&
            (*env_variab.env)[i][len] == '=') {
            *env_variab.env = decaler_les_variables(*env_variab.env, i);
            break;
        }
    }
    return 0;
}

int handle_unsetenv(commands_t *commands, env_variables_t env_variab)
{
    if (commands->next && commands->operators == PIPE)
        return 0;
    if (!commands->array[1]) {
        write(2, "unsetenv: Too few arguments.\n", 29);
        return 84;
    }
    for (int y = 1; commands->array[y]; y++) {
        helper_function_unsetenv(commands->array, env_variab, y);
    }
    return 0;
}
