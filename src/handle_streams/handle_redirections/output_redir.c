/*
** EPITECH PROJECT, 2025
** output_redir.c
** File description:
** output_redir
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

void handle_append_redir(commands_t *cmd, env_variables_t env_variab)
{
    int fd = open(cmd->output_file, O_WRONLY | O_CREAT | O_APPEND, 0664);

    if (fd < 0) {
        write_to_stderr(cmd->output_file);
        clean_child_when_error(cmd, env_variab);
        exit(1);
    }
    dup2(fd, STDOUT_FILENO);
    close(fd);
}

// Handle basic output redirection: > file
void handle_output_redir(commands_t *cmd, env_variables_t env_variab)
{
    int fd = open(cmd->output_file, O_WRONLY | O_CREAT | O_TRUNC, 0664);

    if (fd < 0) {
        write_to_stderr(cmd->output_file);
        clean_child_when_error(cmd, env_variab);
        exit(1);
    }
    dup2(fd, STDOUT_FILENO);
    close(fd);
}
