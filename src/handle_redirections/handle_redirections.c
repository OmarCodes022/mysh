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


// Handle basic input redirection: < file
static void handle_input_redir(commands_t *cmd, env_variables_t env_variab)
{
    int fd = open(cmd->redirect_file, O_RDONLY);

    if (fd < 0) {
        perror(cmd->redirect_file);
        clean_child_when_error(cmd, env_variab);
        exit(1);
        return;
    }
    dup2(fd, STDIN_FILENO);
    close(fd);
}

// Handle basic output redirection: > file
static void handle_output_redir(commands_t *cmd)
{
    int fd = open(cmd->redirect_file, O_WRONLY | O_CREAT | O_TRUNC, 0664);

    if (fd < 0)
        return;
    dup2(fd, STDOUT_FILENO);
    close(fd);
}

void handle_file_redirections(commands_t *cmd, env_variables_t env_variab)
{
    if (cmd->redirections == REDIR_IN)
        handle_input_redir(cmd, env_variab);
    else if (cmd->redirections == REDIR_OUT)
        handle_output_redir(cmd);
}

void backup_fds(int *tmp_in, int *tmp_out, commands_t *commands)
{
    if (commands->prev && commands->prev->operators == PIPE)
        *tmp_in = dup(STDIN_FILENO);
    if (commands->next && commands->operators == PIPE)
        *tmp_out = dup(STDOUT_FILENO);
}

void setup_pipes(commands_t *commands)
{
    if (commands->next && commands->operators == PIPE) {
        pipe(commands->fds);
    }
}

void redirect_streams(commands_t *commands, env_variables_t env_variab)
{
    if (commands->prev && commands->prev->operators == PIPE) {
        dup2(commands->prev->fds[0], STDIN_FILENO);
        close(commands->prev->fds[0]);
    }
    if (commands->next && commands->operators == PIPE) {
        dup2(commands->fds[1], STDOUT_FILENO);
        close(commands->fds[1]);
    }
}

void restore_fds(int tmp_in, int tmp_out, commands_t *commands)
{
    if (commands->prev && commands->prev->operators == PIPE) {
        close(commands->prev->fds[0]);
        dup2(tmp_in, STDIN_FILENO);
        close(tmp_in);
    }
    if (commands->next && commands->operators == PIPE) {
        close(commands->fds[1]);
        dup2(tmp_out, STDOUT_FILENO);
        close(tmp_out);
    }
}
