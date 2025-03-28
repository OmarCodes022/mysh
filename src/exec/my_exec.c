/*
** EPITECH PROJECT, 2025
** my_exec.c
** File description:
** my_exec functions for my minishell 1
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

int handle_segv(int status)
{
    if (WIFSIGNALED(status)) {
        if (WTERMSIG(status) != SIGSEGV)
            return 0;
        if (WCOREDUMP(status)) {
            write(2, "Segmentation fault (core dumped)\n", 33);
        } else {
            write(2, "Segmentation fault\n", 19);
        }
        return 1;
    }
}

void clean_parent(commands_t *commands)
{
    free_array(commands->array);
    free(commands->input_file);
    free(commands->output_file);
}

/// Handles the execution logic for a single child process.
/// Performs all pre-exec logic including:
/// - Logical operator filtering (AND/OR)
/// - Redirections (file + pipe)
/// - Final command execution
///
/// This function is called after forking,
/// and **only runs in the child process**.
pid_t handle_child(commands_t *commands,
    env_variables_t env_variab, int status)
{
    pid_t child = fork();

    if (child != 0)
        return child;
    semi_coulmn(commands, env_variab);
    handle_and_if(commands, env_variab, status);
    handle_or_if(commands, env_variab, status);
    redirect_streams(commands, env_variab);
    handle_file_redirections(commands, env_variab);
    handle_command(commands, env_variab);
    return child;
}

/// Entry point for executing a command node from the parsed list.
/// Handles:
/// - Builtins (immediate execution without fork)
/// - Pipe and file redirection setup
/// - Forking and delegating to child logic
/// - Status tracking and propagation
/// we only wait for the last child process(command(node))
int my_exec(commands_t *commands, env_variables_t env_variab)
{
    static int status;
    pid_t child;
    int tmp_in;
    int tmp_out;

    if (handle_builtins(commands, env_variab, &status))
        return status;
    backup_fds(&tmp_in, &tmp_out, commands);
    setup_pipes(commands);
    child = handle_child(commands, env_variab, status);
    if (child != 0) {
        clean_parent(commands);
        restore_fds(tmp_in, tmp_out, commands);
        if (commands->next && commands->operators == PIPE)
            return status;
        waitpid(child, &status, 0);
        status = !handle_segv(status) ? WEXITSTATUS(status) : status;
        return status;
    }
}
