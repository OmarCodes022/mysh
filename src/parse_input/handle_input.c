/*
** EPITECH PROJECT, 2025
** parce_input.c
** File description:
** parse_input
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


/**
 * @brief Handles a full cycle of command parsing and execution.
 *
 * This function is responsible for:
 *  - Tokenizing the user input (`args`)
 *  - Building a linked list of parsed commands
 *  - Executing each command (one by one, handling pipes, redirections, etc.)
 *  - Freeing the allocated memory after execution
 *
 * If parsing fails or input is invalid, early return is performed.
 *
 * @param args The raw input from the user (usually one full command line).
 * @param env_variab The structure containing all environment-related variabs.
 * @return int The exit status of the last executed command.
 * DEBUG:
 * display_list(args_array);
 * display_cmd_list(commands);
 * return 0;
 */
int handle_input(char **args, env_variables_t env_variab)
{
    static int status;
    commands_t *commands;
    commands_t *head;
    char **args_array = tokenize_input(args);

    if (!args_array)
        return status;
    commands = populate_cmds_linked_list(args_array);
    if (invalid_input(commands))
        return 1;
    head = commands;
    while (head) {
        status = my_exec(head, env_variab);
        head = head->next;
    }
    free_nodes_linked_list(commands);
    return status;
}
