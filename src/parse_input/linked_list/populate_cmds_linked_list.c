/*
** EPITECH PROJECT, 2025
** populate_cmds_linkded_list.c
** File description:
** populate_cmds_linked_list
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


commands_t *create_node(char **cmd)
{
    commands_t *node = malloc(sizeof(commands_t));

    node->array = cmd;
    node->operators = NONE;
    node->input_redir = REDIR_NONE;
    node->output_redir = REDIR_NONE;
    node->input_file = NULL;
    node->output_file = NULL;
    node->next = NULL;
    node->prev = NULL;
    return node;
}

void add_to_list(commands_t **head, commands_t **curr, commands_t *new_node)
{
    if (!*head) {
        *head = new_node;
    } else {
        (*curr)->next = new_node;
        new_node->prev = *curr;
    }
    *curr = new_node;
}

char **extract_clean_cmd(char **args, int start, int end)
{
    char **cmd = malloc(sizeof(char *) * (end - start + 1));
    int j = 0;

    for (int i = start; i < end; i++) {
        if (is_redirection(args[i]) || check_op(args[i]) != NONE) {
            i++;
            continue;
        }
        cmd[j] = my_strdup(args[i]);
        j++;
    }
    cmd[j] = NULL;
    return cmd;
}

static void push_cmd(parse_ctx_t *ctx, int end)
{
    char **cmd = extract_clean_cmd(ctx->args, ctx->start, end);
    commands_t *node = create_node(cmd);

    node->input_redir = ctx->redir_in;
    node->output_redir = ctx->redir_out;
    node->input_file = ctx->file_in ? my_strdup(ctx->file_in) : NULL;
    node->output_file = ctx->file_out ? my_strdup(ctx->file_out) : NULL;
    add_to_list(&ctx->head, &ctx->curr, node);
}

static void set_input_redir(parse_ctx_t *ctx, redirections_t type,
    char *target)
{
    if (ctx->redir_in != REDIR_NONE) {
        ctx->redir_in = REDIR_ERR;
        return;
    }
    ctx->redir_in = type;
    if (!target || check_op(target) != NONE)
        return;
    ctx->file_in = my_strdup(target);
    ctx->index++;
}

static void set_output_redir(parse_ctx_t *ctx, redirections_t type,
    char *target)
{
    if (ctx->redir_out != REDIR_NONE) {
        ctx->redir_out = REDIR_ERR;
        return;
    }
    ctx->redir_out = type;
    if (!target || check_op(target) != NONE)
        return;
    ctx->file_out = my_strdup(target);
    ctx->index++;
}

static void set_redir_state(parse_ctx_t *ctx, char *symbol, char *target)
{
    redirections_t type = check_redir(symbol);

    if (type == REDIR_IN || type == REDIR_HERE_DOC || type == REDIR_IN_DUP)
        set_input_redir(ctx, type, target);
    else
        set_output_redir(ctx, type, target);
}

static void reset_redir_state(parse_ctx_t *ctx)
{
    ctx->redir_in = REDIR_NONE;
    ctx->redir_out = REDIR_NONE;
    if (ctx->file_in) {
        free(ctx->file_in);
        ctx->file_in = NULL;
    }
    if (ctx->file_out) {
        free(ctx->file_out);
        ctx->file_out = NULL;
    }
}

static void handle_operator(parse_ctx_t *ctx)
{
    int end = (ctx->index > ctx->start) ? ctx->index : ctx->index + 1;

    push_cmd(ctx, end);
    ctx->curr->operators = check_op(ctx->args[ctx->index]);
    reset_redir_state(ctx);
    ctx->start = ctx->index + 1;
}

commands_t *populate_cmds_linked_list(char **args)
{
    parse_ctx_t ctx =
        {0, 0, args, NULL, NULL, REDIR_NONE, REDIR_NONE, NULL, NULL};
    int len = array_size(args);

    for (ctx.index = 0; ctx.index <= len; ctx.index++) {
        if (is_redirection(ctx.args[ctx.index])) {
            set_redir_state(&ctx, ctx.args[ctx.index],
                ctx.args[ctx.index + 1]);
            continue;
        }
        if (check_op(ctx.args[ctx.index]) != NONE ||
            ctx.args[ctx.index] == NULL) {
            handle_operator(&ctx);
        }
    }
    free_array(args);
    return ctx.head;
}
