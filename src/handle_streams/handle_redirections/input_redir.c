/*
** EPITECH PROJECT, 2025
** input_redir.c
** File description:
** input_redir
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

char *create_heredoc_tmp(const char *delimiter)
{
    int fd;
    char *line = NULL;
    size_t len = 0;
    char *filename = malloc(64);

    my_str_cpy_new(&filename, "/tmp/.heredoc_file");
    fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    while (1) {
        write(1, "? ", 2);
        if (getline(&line, &len, stdin) == -1)
            break;
        if (my_strncmp(line, delimiter, strlen(delimiter)) == 0 &&
            line[my_strlen(delimiter)] == '\n')
            break;
        write(fd, line, strlen(line));
    }
    free(line);
    close(fd);
    return filename;
}

void handle_heredoc_redir(commands_t *cmd, env_variables_t env_var)
{
    char *tmp = create_heredoc_tmp(cmd->input_file);

    free(cmd->input_file);
    cmd->input_file = tmp;
    handle_input_redir(cmd, env_var);
}

// Handle basic input redirection: < file
void handle_input_redir(commands_t *cmd, env_variables_t env_variab)
{
    int fd = open(cmd->input_file, O_RDONLY);

    if (fd < 0) {
        write_to_stderr(cmd->input_file);
        clean_child_when_error(cmd, env_variab);
        exit(1);
    }
    dup2(fd, STDIN_FILENO);
    close(fd);
}
