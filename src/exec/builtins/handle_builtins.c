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
#include <mysh.h>
#include <myint.h>
#include <ctype.h>
#include <mystd.h>


const builtin_commands_t bi_table[] = {
    {"cd", &handle_cd},
    {"setenv", &handle_setenv},
    {"unsetenv", &handle_unsetenv}
};

int handle_exit(commands_t *commands, env_variables_t env_variab, int status)
{
    int return_code;

    if (commands->next && commands->operators == PIPE)
        return 1;
    if (commands->array[1] != NULL) {
        return_code = my_getnbr(commands->array[1]);
    } else {
        return_code = status;
    }
    free(*env_variab.HOME);
    free(*env_variab.OLDPWD);
    free_array(*env_variab.env);
    free_nodes_content(commands);
    free_nodes_linked_list(commands);
    exit(return_code);
}

void handle_bi_cmds_redirections(int *iofds, commands_t *commands,
    env_variables_t env_variab)
{
    backup_fds(iofds, iofds + 1, commands);
    setup_pipes(commands);
    redirect_streams(commands, env_variab);
}

int handle_builtins(commands_t *commands, env_variables_t env_variab,
    int *status)
{
    int tmp[2];

    if (my_strcmp("exit", commands->array[0]) == 0) {
        handle_bi_cmds_redirections(tmp, commands, env_variab);
        handle_exit(commands, env_variab, *status);
        free_array(commands->array);
        restore_fds(tmp[0], tmp[1], commands);
        return 1;
    }
    for (int i = 0; i <
        (sizeof(bi_table) / sizeof(bi_table[0])); i++) {
        if (my_strcmp(commands->array[0], bi_table[i].command) == 0) {
            handle_bi_cmds_redirections(tmp, commands, env_variab);
            *status = bi_table[i].handle_the_builtin(commands, env_variab);
            free_array(commands->array);
            restore_fds(tmp[0], tmp[1], commands);
            return 1;
        }
    }
    return 0;
}
