/*
** EPITECH PROJECT, 2025
** handle_redirections.c
** File description:
** handle_redirections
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

int exec_2(char **arg, env_variables_t env_variab, int *fds)
{
    static int status;
    pid_t child;
    int tmp = dup(STDOUT_FILENO);

    child = fork();
    if (child == 0) {
        dup2(fds[1], STDOUT_FILENO);
        handle_command(arg, env_variab);
    } else {
        free_array(arg);
        waitpid(child, &status, 0);
        close(fds[1]);
        dup2(tmp, STDOUT_FILENO);
        close(tmp);
        if (!handle_segv(status))
            status = WEXITSTATUS(status);
        return status;
    }
}

char **handle_pipe(char **args, env_variables_t env_variables, int *fds)
{
    if (pipe(fds) == -1) {
        my_printf("pipe failed\n");
        exit(84);
    }
    exec_2(args, env_variables, fds);
}

void divide_array(int special_arg_id, char ***args, char ***new_array)
{
    int i;
    int new_array_length;

    for (new_array_length = 0; (*args)[new_array_length + special_arg_id + 1];
        new_array_length++);
    (*new_array) = malloc((new_array_length + 1) * sizeof(char *));
    for (i = 0; (*args)[i + special_arg_id + 1]; i++) {
        (*new_array)[i] = my_strdup((*args)[i + special_arg_id + 1]);
        free((*args)[i + special_arg_id + 1]);
        (*args)[i + special_arg_id + 1] = NULL;
    }
    (*new_array)[i] = NULL;
    free((*args)[special_arg_id]);
    (*args)[special_arg_id] = NULL;
}

//if ((*args)[special_arg_index + 1] == NULL) {
//    my_printf("Invalid null command.\n");
//    return 0;
//}
int handle_redirections(int special_arg_index, char ***args,
    env_variables_t env_variab, int *fds)
{
    char **new_array;

    if ((*args)[special_arg_index][0] == '|') {
        divide_array(special_arg_index, args, &new_array);
        handle_pipe(*args, env_variab, fds);
        (*args) = new_array;
        return 1;
    }
    if ((*args)[special_arg_index][0] == ';') {
        divide_array(special_arg_index, args, &new_array);
        my_exec(*args, env_variab, fds);
        (*args) = new_array;
        return 1;
    }
    return 0;
}
