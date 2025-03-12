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
#include <minishell1.h>
#include <string.h>

int count_env_lines(char **env)
{
    int count = 0;

    while (env[count])
        count++;
    return count;
}

static char *get_curr_path(void)
{
    return getcwd(NULL, 0);
}

void show_path(void)
{
    char *cur_path = get_curr_path();

    my_printf("\033[1;38;5;93m%s\033[0m \033[1;38;5;226m$>\033[0m ", cur_path);
    free(cur_path);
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
    write(1, "\n", 1);
    return exec_status;
}

int handle_std_input(int ac, char **av, env_variables_t env_variab)
{
    char *buff = NULL;
    size_t len;
    int status;
    int exec_status;
    int *fds;

    status = getline(&buff, &len, stdin);
    for (int i = 0; status >= 0; i++) {
        buff[(status) - 1] = '\0';
        exec_status = handle_input(&buff, env_variab);
        status = getline(&buff, &len, stdin);
    }
    return exec_status;
}

int main(int ac, char **av, char **env)
{
    char **env_m = malloc((count_env_lines(env) + 1) * sizeof(char *));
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
    if (!isatty(STDIN_FILENO))
        return handle_std_input(ac, av, env_variab);
    return handle_user_input(ac, av, env_variab);
}

//int main() {
//    char *str = my_strdup("\"lol -l\" lol2 \" lol3\" end");
//    char **array = my_str_to_word_array_new(str, " \t");
//    display_list(array);
//    free(str);
//    free_array(array);
//}
