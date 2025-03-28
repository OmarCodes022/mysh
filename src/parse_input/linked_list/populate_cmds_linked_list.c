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
#include <mysh.h>
#include <myint.h>
#include <string.h>
#include <stdbool.h>


/**
 * @brief Parses the full command line into a structured list of commands.
 *
 * This function is the core of your shell parser. It takes a NULL-terminated
 * array of strings (from `tokenize_input`) and breaks it down into:
 *   - individual commands
 *   - their redirections (input/output/heredocs, etc.)
 *   - the logical operators between them (like `|`, `;`, `&&`, etc.)
 *
 * Each parsed command is stored as a node in a doubly linked list of
 * `commands_t`, where each node contains:
 *   - the command and its arguments
 *   - any associated redirections
 *   - the operator that connects it to the next command
 *
 * Parsing is handled with a context (`parse_ctx_t`) that keeps track of:
 *   - the current parsing range (start and index)
 *   - redirection states (input/output type and file)
 *   - the list of command nodes (head and current/tail)
 *
 * As it iterates:
 *   - If it sees a redirection, it records the type and its target.
 *   - If it sees a logical operator or the end of input, it finalizes
 *     the current command with `push_cmd`, resets the redirection state,
 *     and prepares for the next.
 *
 * @param args A tokenized array of the user's input line.
 *             Example: {"ls", "-l", ">", "file.txt", "|", "wc", "-l", NULL}
 *
 * @return Pointer to the head of the linked list of command nodes.
 *
 */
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
