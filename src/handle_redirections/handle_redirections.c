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

static const redir_handler_t output_redir_handlers[] = {
    {REDIR_OUT, handle_output_redir},
    {REDIR_APPEND, handle_append_redir},
    {REDIR_NONE, NULL}
};

// Handle basic input redirection: < file
static void handle_input_redir(commands_t *cmd, env_variables_t env_variab)
{
    int fd = open(cmd->input_file, O_RDONLY);

    if (fd < 0) {
        write_to_stderr(cmd->input_file);
        clean_child_when_error(cmd, env_variab);
        exit(1);
    }
    dup2(fd, STDIN_FILENO);
    close(fd);
}

// Handle basic output redirection: > file
static void handle_output_redir(commands_t *cmd, env_variables_t env_variab)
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

static void handle_append_redir(commands_t *cmd, env_variables_t env_variab)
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

void handle_file_redirections(commands_t *cmd, env_variables_t env_var)
{
    if (cmd->input_redir != REDIR_NONE)
        handle_input_redir(cmd, env_var);
    for (int i = 0; output_redir_handlers[i].redir_func_t != NULL; i++) {
        if (output_redir_handlers[i].type == cmd->output_redir) {
            output_redir_handlers[i].redir_func_t(cmd, env_var);
            break;
        }
    }
}
