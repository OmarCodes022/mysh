/*
** EPITECH PROJECT, 2025
** builtin_cd.c
** File description:
** custom built cd for my minishell1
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

char *parse_env(char *variable, char **env)
{
    int len = my_strlen(variable);

    for (int i = 0; env[i]; i++) {
        if (my_strncmp(env[i], variable, len) == 0 && env[i][len] == '=') {
            return env[i] + len + 1;
        }
    }
    return NULL;
}

char **build_setenv_args(const char *var_name, char *value)
{
    char **args = malloc(4 * sizeof(char *));

    args[0] = my_strdup("setenv");
    args[1] = my_strdup(var_name);
    args[2] = my_strdup(value);
    args[3] = NULL;
    return args;
}

commands_t *creat_tmp_node(char **array)
{
    commands_t *new_node = malloc(sizeof(commands_t));

    new_node->array = array;
    new_node->prev = NULL;
    new_node->next = NULL;
    return new_node;
}

env_variables_t update_env_variables_struct(env_variables_t env_variab,
    char *old_pwd)
{
    int temp;
    char *curr = getcwd(NULL, 0);
    char **args = build_setenv_args("PWD", curr);
    commands_t *tmp = creat_tmp_node(args);

    free(curr);
    handle_builtins(tmp, env_variab, &temp);
    free_nodes_linked_list(tmp);
    args = build_setenv_args("OLDPWD", old_pwd);
    tmp = creat_tmp_node(args);
    handle_builtins(tmp, env_variab, &temp);
    free_nodes_linked_list(tmp);
    if (*env_variab.OLDPWD)
        free(*env_variab.OLDPWD);
    *env_variab.OLDPWD = old_pwd ? my_strdup(old_pwd) : NULL;
    free(old_pwd);
    return env_variab;
}

int handle_cd(commands_t *commands, env_variables_t env_variab)
{
    char *prev_pwd = NULL;
    char *target_dir = NULL;

    if (commands->next && commands->operators == PIPE)
        return 0;
    prev_pwd = getcwd(NULL, 0);
    if (commands->array[1] == NULL || commands->array[1][0] == '~') {
        target_dir = *env_variab.HOME ? *env_variab.HOME : "";
    } else if (commands->array[1][0] == '-') {
        target_dir = *env_variab.OLDPWD ? *env_variab.OLDPWD : "";
    } else {
        target_dir = commands->array[1];
    }
    if (chdir(target_dir) == -1) {
        write_to_stderr(target_dir);
        free(prev_pwd);
        return 84;
    }
    update_env_variables_struct(env_variab, prev_pwd);
    return 0;
}
