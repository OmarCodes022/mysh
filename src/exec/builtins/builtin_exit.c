/*
** EPITECH PROJECT, 2025
** builtin_exit.c
** File description:
** builtin_exit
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
