/*
** EPITECH PROJECT, 2025
** handle_bin_commands.c
** File description:
** handle all the binary commandes for the minishell1 (/bin/ls , /user/bin/ls)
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
#include <string.h>
#include <errno.h>


void write_to_stderr(char *command)
{
    char *str = strerror(errno);

    write(2, command, my_strlen(command));
    write(2, ": ", 2);
    write(2, str, my_strlen(str));
    if (errno == ENOEXEC)
        write(2, ". Binary file not executable", 28);
    write(2, ".\n", 2);
}

void handle_command(commands_t *cmd, env_variables_t env_variabs)
{
    char *program;
    struct stat buffer;

    if (my_strstr(cmd->array[0], "/") == NULL)
        program = build_bin_path(cmd->array[0], *env_variabs.env);
    else
        program = my_strdup(cmd->array[0]);
    execve(program, (cmd->array), *env_variabs.env);
    if (stat(program, &buffer) == 0) {
        write_to_stderr(cmd->array[0]);
    } else {
        write(2, cmd->array[0], my_strlen(cmd->array[0]));
        write(2, ": Command not found.\n", 21);
    }
    free(program);
    clean_child_when_error(cmd, env_variabs);
    exit(1);
}
