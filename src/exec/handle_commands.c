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
#include <minishell1.h>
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

static char *get_path_variable(char **env)
{
    char *buff = parse_env("PATH", env);

    return buff ? my_strdup(buff) : my_strdup("/bin/");
}

char *build_full_path(char *dir, char *command)
{
    char *full_path = malloc(my_strlen(dir) + my_strlen(command) + 2);

    my_str_cpy_new(&full_path, dir);
    my_str_cat_new(&full_path, "/");
    my_str_cat_new(&full_path, command);
    return full_path;
}

char *find_executable_path(char *paths, char *command)
{
    char *dir_path;
    char *full_path;
    char *token = strtok(paths, ":");
    struct stat st;

    while (token) {
        dir_path = my_strdup(token);
        full_path = build_full_path(token, command);
        if (stat(full_path, &st) == 0) {
            free(full_path);
            return dir_path;
        }
        free(full_path);
        free(dir_path);
        token = strtok(NULL, ":");
    }
    return NULL;
}

char *search_in_path(char *command, char **env)
{
    char *dir_path;
    char *paths = get_path_variable(env);

    if (!paths)
        return my_strdup("/bin");
    dir_path = find_executable_path(paths, command);
    free(paths);
    return dir_path;
}

static char *build_bin_path(char *command, char **env)
{
    char *res = malloc(sizeof(char));
    char *path = search_in_path(command, env);

    my_str_cpy_new(&res, path);
    my_str_cat_new(&res, "/");
    my_str_cat_new(&res, command);
    free(path);
    return res;
}

void handle_command(commands_t *cmd, env_variables_t env_variabs)
{
    char *program;
    struct stat buffer;

    if (my_strstr(cmd->array[0], "/") == NULL)
        program = build_bin_path(cmd->array[0], *env_variabs.env);
    else
        program = my_strdup(cmd->array[0]);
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
