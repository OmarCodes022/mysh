/*
** EPITECH PROJECT, 2025
** split_input.c
** File description:
** split_input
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

int count_new_size(char **args_array, const char *specials)
{
    int count = 0;

    for (int i = 0; args_array[i]; i++)
        for (char *p = args_array[i]; *p; p++)
            count += (my_strpbrk(p, specials) ? 2 : 1);
    return count;
}

void add_token(char **new_args, int *index, char *token, int length)
{
    new_args[*index] = my_strndup(token, length);
    (*index)++;
}

void process_string(char **new_args, int *index, char *token,
    const char *specials)
{
    char *special_pos;
    int special_index;

    while (*token) {
        special_pos = my_strpbrk(token, specials);
        if (!special_pos)
            return add_token(new_args, index, token, strlen(token));
        special_index = special_pos - token;
        if (special_index)
            add_token(new_args, index, token, special_index);
        add_token(new_args, index, special_pos, 1);
        token = special_pos + 1;
    }
}

char **split_special_chars(char **args_array, const char *specials)
{
    int count;
    char **new_args;
    int index = 0;

    if (!args_array)
        return NULL;
    count = count_new_size(args_array, specials);
    new_args = malloc((count + 1) * sizeof(char *));
    for (int i = 0; args_array[i]; i++)
        process_string(new_args, &index, args_array[i], specials);
    new_args[index] = NULL;
    free_array(args_array);
    return new_args;
}

char **tokenize_input(char **args)
{
    char **args_array = my_str_to_word_array_new(*args, " \t");

    free(*args);
    *args = NULL;
    args_array = split_special_chars(args_array, ";|");
    return args_array;
}
