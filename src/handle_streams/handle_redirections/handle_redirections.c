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
#include <mysh.h>
#include <myint.h>
#include <string.h>

static const redir_handler_t output_redir_handlers[] = {
    {REDIR_OUT, handle_output_redir},
    {REDIR_APPEND, handle_append_redir},
    {REDIR_OUT_FORCE, handle_append_redir},
    {REDIR_NONE, NULL}
};

const redir_handler_t input_redir_handlers[] = {
    {REDIR_IN, handle_input_redir},
    {REDIR_HERE_DOC, handle_heredoc_redir},
    {REDIR_NONE, NULL},
};

void handle_file_redirections(commands_t *cmd, env_variables_t env_var)
{
    for (int i = 0; input_redir_handlers[i].redir_func_t != NULL; i++) {
        if (input_redir_handlers[i].type == cmd->input_redir) {
            input_redir_handlers[i].redir_func_t(cmd, env_var);
            break;
        }
    }
    for (int i = 0; output_redir_handlers[i].redir_func_t != NULL; i++) {
        if (output_redir_handlers[i].type == cmd->output_redir) {
            output_redir_handlers[i].redir_func_t(cmd, env_var);
            break;
        }
    }
}
