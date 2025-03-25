/*
** EPITECH PROJECT, 2025
** find_operator.c
** File description:
** find_operator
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

static const operators_map_t op_map[] = {
    {"|", PIPE},
    {"&&", AND_IF},
    {"||", OR_IF},
    {";", SEMI_COLUMN},
    {NULL, NONE},
};

static operators_t find_op_type(const char *symbol)
{
    for (int i = 0; op_map[i].symbol; i++) {
        if (!my_strcmp(symbol, op_map[i].symbol))
            return op_map[i].type;
    }
    return NONE;
}

operators_t check_op(const char *redir)
{
    if (!redir)
        return NONE;
    return find_op_type(redir);
}
