/*
** EPITECH PROJECT, 2025
** linked_list.c
** File description:
** linked_list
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

/**
 * @brief Extracts the actual command from a range of tokenized arguments.
 *
 * This function skips:
 * - Redirection symbols (`<`, `>`, etc.) and their target files.
 * - Logical operators (`|`, `&&`, `;`, etc.)
 *
 * It copies only the executable and its arguments into a new array.
 * The result is a clean command array you can safely execute with `execve`.
 *
 * Example:
 *   Input: {"ls", "-l", ">", "file.txt", NULL}
 *   Output: {"ls", "-l", NULL}
 *
 * @param args The full argument list (tokenized).
 * @param start Index to start from.
 * @param end Index to stop before.
 *
 * @return A NULL-terminated, dynamically allocated array of strings.
 *
 */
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

/**
 * @brief Finalizes and pushes a command into the linked list.
 *
 * This takes a full command slice (from `ctx->start` to `end`) and:
 * - Extracts a clean command array (using `extract_clean_cmd`)
 * - Creates a new node with default values (`create_node`)
 * - Copies redirection types and target filenames from the parsing context.
 * - Adds the node to the current list via `add_to_list`.
 *
 * This modular approach makes each command + redir self-contained.
 *
 * @param ctx The parsing context (tracks state between tokens).
 * @param end The index at which the current command ends.
 */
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

/**
 * @brief Handles encountering a logical or shell operator (e.g., `|`, `;`).
 *
 * When we hit an operator, it means the current command is done.
 * This:
 * - Pushes the current command into the list using `push_cmd`.
 * - Sets the operator type for the just-added command.
 * - Resets redirection state for the next command.
 * - Advances the start index for the next parse chunk.
 */
void handle_operator(parse_ctx_t *ctx)
{
    int end = (ctx->index > ctx->start) ? ctx->index : ctx->index + 1;

    push_cmd(ctx, end);
    ctx->curr->operators = check_op(ctx->args[ctx->index]);
    reset_redir_state(ctx);
    ctx->start = ctx->index + 1;
}
