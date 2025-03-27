/*
** EPITECH PROJECT, 2025
** main.c
** File description:
** a main file for the minishell1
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
#include <string.h>


void show_path(void)
{
    char *cur_path;

    if (!isatty(STDIN_FILENO))
        return;
    cur_path = getcwd(NULL, 0);
    my_printf("\033[1;38;5;93m%s\033[0m \033[1;38;5;226m$>\033[0m ", cur_path);
    free(cur_path);
}

void control_d(env_variables_t env_variab, char *buff)
{
    free(*env_variab.HOME);
    free(*env_variab.OLDPWD);
    free_array(*env_variab.env);
    free(buff);
    if (!isatty(STDIN_FILENO))
        return;
    write(1, "\n", 1);
}

int handle_user_input(int ac, char **av, env_variables_t env_variab)
{
    char *buff = NULL;
    size_t len;
    int status;
    int exec_status;

    show_path();
    status = getline(&buff, &len, stdin);
    for (int i = 0; status >= 0; i++) {
        buff[(status) - 1] = '\0';
        exec_status = handle_input(&buff, env_variab);
        show_path();
        status = getline(&buff, &len, stdin);
    }
    control_d(env_variab, buff);
    return exec_status;
}

int main(int ac, char **av, char **env)
{
    char **env_m = malloc((array_size(env) + 1) * sizeof(char *));
    char *home_value;
    char *oldpwd_value;
    env_variables_t env_variab = {0};
    int i;

    for (i = 0; env[i]; i++)
        env_m[i] = my_strdup(env[i]);
    env_m[i] = NULL;
    home_value = my_strdup(parse_env("HOME", env_m));
    oldpwd_value = my_strdup(parse_env("OLDPWD", env_m));
    env_variab.env = &env_m;
    env_variab.HOME = &home_value;
    env_variab.OLDPWD = &oldpwd_value;
    return handle_user_input(ac, av, env_variab);
}
