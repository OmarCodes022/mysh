/*
** EPITECH PROJECT, 2025
** find_redir.c
** File description:
** find_redir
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
#include <stdbool.h>

static const redir_entry_t redir_map[] = {
    {">", REDIR_OUT},
    {">>", REDIR_APPEND},
    {"<", REDIR_IN},
    {"<<", REDIR_HERE_DOC},
    {">>|", REDIR_OUT_FORCE},
    {">&", REDIR_OUT_ERR},
    {"<&", REDIR_IN_DUP},
    {"<<<", REDIR_HERE_STR},
    {NULL, REDIR_NONE},
};

static redirections_t find_redir_type(const char *symbol)
{
    for (int i = 0; redir_map[i].symbol; i++) {
        if (!my_strcmp(symbol, redir_map[i].symbol))
            return redir_map[i].type;
    }
    return REDIR_NONE;
}

redirections_t check_redir(const char *redir)
{
    if (!redir)
        return REDIR_NONE;
    return find_redir_type(redir);
}

bool redirection_requires_file(redirections_t type)
{
    return type == REDIR_IN || type == REDIR_OUT ||
        type == REDIR_APPEND || type == REDIR_OUT_FORCE ||
        type == REDIR_OUT_ERR || type == REDIR_IN_DUP ||
        type == REDIR_HERE_DOC || type == REDIR_HERE_STR;
}

bool is_redirection(char *arg)
{
    return check_redir(arg) != REDIR_NONE;
}

bool is_input_redir(redirections_t type)
{
    return type == REDIR_IN || type == REDIR_HERE_DOC || type == REDIR_IN_DUP;
}

bool is_output_redir(redirections_t type)
{
    return type == REDIR_OUT || type == REDIR_APPEND || type == REDIR_OUT_FORCE
        || type == REDIR_OUT_ERR || type == REDIR_HERE_STR;
}
