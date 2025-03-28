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
#include <mysh.h>
#include <myint.h>
#include <string.h>


/// Static array listing all special shell operator strings
/// used for detection and token splitting.
/// IF u add for example `>>>` u need to add it in the beginning
const char *special_operators[] = {
    "<<<", ">>|", ">>", "<<", "&&", "||", ">&", "<&", "|", ";", ">", "<", NULL
};

/// Checks if the given string starts with any special shell operator.
/// Operators include: `|`, `||`, `&&`, `>`, `>>`, `>>|`, `<<`, `<`, `<<<`, etc
const char *get_operator(const char *str)
{
    for (int i = 0; special_operators[i]; i++) {
        if (my_strncmp(str, special_operators[i],
                my_strlen(special_operators[i])) == 0)
            return special_operators[i];
    }
    return NULL;
}

int get_token_length(char *token)
{
    int len = 0;

    while (token[len] && !get_operator(&token[len]))
        len++;
    return len;
}

static void add_token(char **new_args, int *index, char *token, int length)
{
    new_args[*index] = my_strndup(token, length);
    (*index)++;
}

static void process_string(char **new_args, int *index, char *token)
{
    const char *op;
    int len;

    while (*token) {
        op = get_operator(token);
        if (op) {
            add_token(new_args, index, token, strlen(op));
            token += my_strlen(op);
        } else {
            len = get_token_length(token);
            add_token(new_args, index, token, len);
            token += len;
        }
    }
}

/// Calculates the total number of tokens required after splitting operators.
/// This is used to allocate the correct amount of memory for the result.
static int count_new_size(char **args_array)
{
    int count = 0;
    char *token;
    const char *op;
    int len;

    for (int i = 0; args_array[i]; i++) {
        token = args_array[i];
        while (*token) {
            op = get_operator(token);
            len = op ? my_strlen(op) : get_token_length(token);
            count++;
            token += len;
        }
    }
    return count;
}

static char **split_special_chars(char **args_array)
{
    int count;
    char **new_args;
    int index = 0;

    if (!args_array)
        return NULL;
    count = count_new_size(args_array);
    new_args = malloc((count + 1) * sizeof(char *));
    for (int i = 0; args_array[i]; i++)
        process_string(new_args, &index, args_array[i]);
    new_args[index] = NULL;
    free_array(args_array);
    return new_args;
}

/// Tokenizes the raw input string into a cleaned, structured array of strings:
/// - Splits on whitespace and tabs.
/// - Separates special operators like `>>`, `&&`, `|`, etc. into tokens.
/// - Handles combined cases like `ls>>file` or `echo hi&&ls`.
///
/// @param args Pointer to a string pointer containing the raw input line.
///        This string will be freed inside this function.
/// @return A null-terminated array of cleaned and split tokens.
/// DEBUG:
/// display_list(args_array);
char **tokenize_input(char **args)
{
    char **args_array = my_str_to_word_array_new(*args, " \t");

    free(*args);
    *args = NULL;
    args_array = split_special_chars(args_array);
    return args_array;
}
