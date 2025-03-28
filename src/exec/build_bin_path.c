/*
** EPITECH PROJECT, 2025
** build_bin_path.c
** File description:
** build_bin_path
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

/*
** This file provides utilities to locate the full path of a command
** (e.g., "ls", "echo") using the system's `PATH` environment variable.
**
** Function Roles:
** ---------------
** - Extract the PATH variable (`get_path_variable`)
** - Search through directories in PATH (`find_executable_path`)
** - Construct valid absolute command paths (`build_full_path`)
** - Combine all logic to find executable (`search_in_path`)
** - Final function to return full binary path (`build_bin_path`)
**
** Typical Use Case:
** -----------------
** These functions are used before executing external commands in the shell.
** They ensure that a command like "ls" is resolved to "/bin/ls" or similar,
** so that `execve()` can be called properly.
*/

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

char *build_bin_path(char *command, char **env)
{
    char *res = malloc(sizeof(char));
    char *path = search_in_path(command, env);

    my_str_cpy_new(&res, path);
    my_str_cat_new(&res, "/");
    my_str_cat_new(&res, command);
    free(path);
    return res;
}
