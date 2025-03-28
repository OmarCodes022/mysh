/*
** EPITECH PROJECT, 2025
** error_handling_input.c
** File description:
** error_handling_input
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

void clean_child_when_error(commands_t *cmd, env_variables_t env_variabs)
{
    free(*env_variabs.HOME);
    free(*env_variabs.OLDPWD);
    free_array(*env_variabs.env);
    free_nodes_content(cmd);
    free_nodes_linked_list(cmd);
}

void free_nodes_linked_list(commands_t *commands)
{
    commands_t *tmp;

    while (commands) {
        tmp = commands;
        commands = commands->next;
        free(tmp);
    }
}

void free_nodes_content(commands_t *commands)
{
    commands_t *head = commands;

    while (head) {
        free_array(head->array);
        head->array = NULL;
        free(commands->input_file);
        commands->input_file = NULL;
        free(commands->output_file);
        commands->output_file = NULL;
        head = head->next;
    }
}

/// Detects pipes (|, &&, ||) with a missing command before or after.
/// Example: `| ls`, `ls ||`, or `ls | | grep`
static int has_pipe_with_null_command(commands_t *head)
{
    for (commands_t *cmds = head; cmds; cmds = cmds->next) {
        if (cmds->next &&
                (cmds->operators == PIPE ||
                cmds->operators == AND_IF ||
                cmds->operators == OR_IF) &&
            (!cmds->next->array[0] || !cmds->array[0])) {
            write(2, "Invalid null command.\n", 22);
            return 1;
        }
    }
    return 0;
}

/// Detects redirection operators (e.g. `<`, `>`) that are missing a filename.
/// Example: `ls >` or `cat <`
static int has_redirection_without_file(commands_t *head)
{
    for (commands_t *cmds = head; cmds; cmds = cmds->next) {
        if ((cmds->input_redir != REDIR_NONE && !cmds->input_file) ||
            (cmds->output_redir != REDIR_NONE && !cmds->output_file)) {
            write(2, "Missing name for redirect.\n", 27);
            return 1;
        }
    }
    return 0;
}

/// Detects cases where a redirection is used but no command is specified.
/// Example: `> file` or `< input.txt` with no actual command.
static int has_redirection_without_command(commands_t *head)
{
    for (commands_t *cmds = head; cmds; cmds = cmds->next) {
        if (!cmds->array[0] &&
            (cmds->input_redir != REDIR_NONE ||
                cmds->output_redir != REDIR_NONE)) {
            write(2, "Invalid null command.\n", 22);
            return 1;
        }
    }
    return 0;
}

/// Detects ambiguous redirection scenarios:
/// - Mixing pipes with redirection (e.g. `cat < input | grep`)
/// - Duplicate redirections on the same side (e.g. `echo hi > file1 > file2`)
/// - Internally marked errors (REDIR_ERR)
static int has_ambiguous_redirection(commands_t *head)
{
    for (commands_t *cmd = head; cmd; cmd = cmd->next) {
        if (cmd->output_redir != REDIR_NONE && cmd->operators == PIPE) {
            write(2, "Ambiguous output redirect.\n", 27);
            return 1;
        }
        if ((cmd->input_redir != REDIR_NONE &&
            cmd->input_redir != REDIR_HERE_DOC) && cmd->operators == PIPE) {
            write(2, "Ambiguous input redirect.\n", 26);
            return 1;
        }
        if (cmd->input_redir == REDIR_ERR) {
            write(2, "Ambiguous input redirect.\n", 26);
            return 1;
        }
        if (cmd->output_redir == REDIR_ERR) {
            write(2, "Ambiguous output redirect.\n", 27);
            return 1;
        }
    }
    return 0;
}

int invalid_input(commands_t *commands)
{
    if (has_pipe_with_null_command(commands) ||
        has_redirection_without_file(commands) ||
        has_redirection_without_command(commands) ||
        has_ambiguous_redirection(commands)) {
        free_nodes_content(commands);
        free_nodes_linked_list(commands);
        return 1;
    }
    return 0;
}
