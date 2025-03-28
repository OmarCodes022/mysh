/*
** EPITECH PROJECT, 2025
** redir_state.c
** File description:
** redir_state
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


/**
 * @brief Sets input redirection in the parser context.
 *
 * Handles redirection types like `<`, `<<`, and `<&`.
 * If multiple input redirections are detected in a single command,
 * this sets the type to `REDIR_ERR`, so later you can print:
 * "Ambiguous input redirect."
 *
 * Only valid targets are stored. If the target is missing or an operator
 * (like `|`), we avoid storing it and let later logic handle the error.
 *
 * @param ctx The parsing context tracking redirection state.
 * @param type The redirection type (already parsed).
 * @param target The filename or descriptor following the redirection symbol.
 */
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

/**
 * @brief Resets redirection state in the parsing context.
 *
 * Should be called after each full command has been parsed (e.g., after `;`).
 * - Clears both input and output redirection types.
 * - Frees and NULLs out `file_in` and `file_out` to avoid reuse or leaks.
 */
void reset_redir_state(parse_ctx_t *ctx)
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

/**
 * @brief Determines whether a redirection is input or output,
 *        and delegates to the correct setter.
 *
 * Example:
 *   - `>` calls `set_output_redir`
 *   - `<` calls `set_input_redir`
 */
void set_redir_state(parse_ctx_t *ctx, char *symbol, char *target)
{
    redirections_t type = check_redir(symbol);

    if (type == REDIR_IN || type == REDIR_HERE_DOC || type == REDIR_IN_DUP)
        set_input_redir(ctx, type, target);
    else
        set_output_redir(ctx, type, target);
}
