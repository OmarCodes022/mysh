/*
** EPITECH PROJECT, 2025
** handle_executable.c
** File description:
** handle all the executable files for the minishell1 (./my_ls)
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

void handle_executable(char **arg, char **env)
{
    if (my_strstr(arg[0], "/") != NULL) {
        if (access((arg[0]), F_OK && X_OK) == 0) {
            execve((arg[0]), (arg), env);
        } else {
            perror((arg[0] + 2));
            free_array(arg);
            free_array(env);
            exit(1);
        }
    }
}
