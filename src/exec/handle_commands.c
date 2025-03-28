/*
** EPITECH PROJECT, 2025
** handle_bin_commands.c
** File description:
** handle all the binary commandes for the minishell1 (/bin/ls , /user/bin/ls)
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
#include <errno.h>


void write_to_stderr(char *command)
{
    char *str = strerror(errno);

    write(2, command, my_strlen(command));
    write(2, ": ", 2);
    write(2, str, my_strlen(str));
    if (errno == ENOEXEC)
        write(2, ". Binary file not executable", 28);
    write(2, ".\n", 2);
}

char **append_color_flag(char **args)
{
    int count = array_size(args);
    char **new_args = malloc(sizeof(char *) * (count + 2));

    for (int i = 0; i < count; i++)
        new_args[i] = my_strdup(args[i]);
    new_args[count] = my_strdup("--color=auto");
    new_args[count + 1] = NULL;
    return new_args;
}

void coulour_commands(char **args, char ***target)
{
    char **new_array;

    if (args && args[0] &&
        (my_strcmp(args[0], "grep") == 0 || my_strcmp(args[0], "ls") == 0)) {
        new_array = append_color_flag(args);
        free_array(*target);
        *target = new_array;
    }
}

/// Attempts to execute the command stored in the `commands_t` struct.
/// Handles building the full path (if needed), appending special flags
/// (like colors for `ls`), and executing the binary via `execve`.
///
/// If execution fails, it handles:
/// - Reporting meaningful errors (e.g. command not found or permission denied)
/// - Cleaning all memory
/// - Exiting the child process with error
void handle_command(commands_t *cmd, env_variables_t env_variabs)
{
    char *program;
    struct stat buffer;

    if (my_strstr(cmd->array[0], "/") == NULL)
        program = build_bin_path(cmd->array[0], *env_variabs.env);
    else
        program = my_strdup(cmd->array[0]);
    coulour_commands(cmd->array, &cmd->array);
    execve(program, (cmd->array), *env_variabs.env);
    if (stat(program, &buffer) == 0) {
        write_to_stderr(cmd->array[0]);
    } else {
        write(2, cmd->array[0], my_strlen(cmd->array[0]));
        write(2, ": Command not found.\n", 21);
    }
    free(program);
    clean_child_when_error(cmd, env_variabs);
    exit(1);
}

