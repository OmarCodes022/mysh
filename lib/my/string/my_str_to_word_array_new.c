/*
** EPITECH PROJECT, 2025
** my_str_to_word_array_new.c
** File description:
** str to array with delim
*/

#include <stdlib.h>
#include <mystring.h>
#include <stdio.h>
#include <stdbool.h>

static bool is_valid_string(char *str)
{
    str++;
    while (*str) {
        if (*str == '\"')
            return true;
        str++;
    }
    return false;
}

/*
** Assumes the given string is not NULL,
** starts with a double quote, is a valid string,
** and is null terminated.
*/
static size_t substring_length(const char *str)
{
    size_t length;

    for (length = 1; str[length] != '"'; length++);
    return length + 1;
}

static size_t word_lenth(char *str, char *delim)
{
    size_t word_length = 0;

    if (*str == '\"' && is_valid_string(str))
        return substring_length(str);
    while (*str) {
        if (*str == '\"' && is_valid_string(str))
            return word_length;
        if (my_strchr(delim, *str))
            return word_length;
        word_length++;
        str++;
    }
    return word_length;
}

int count_words(char *str, char *delim)
{
    int count = 0;

    while (*str) {
        while (*str && my_strchr(delim, *str))
            str++;
        if (*str) {
            count++;
            str += word_lenth(str, delim);
        }
    }
    return count;
}

char *edit_str(char *str)
{
    int len = my_strlen(str);
    char *new_str = malloc((len - 1) * sizeof(char));
    int i;

    for (i = 0; i < len - 2; i++)
        new_str[i] = str[i + 1];
    new_str[i] = '\0';
    free(str);
    return new_str;
}

char **extract_quoted_text(char ***res)
{
    for (int i = 0; (*res)[i]; i++) {
        if ((*res)[i][0] == '\"' && is_valid_string((*res)[i])) {
            (*res)[i] = edit_str((*res)[i]);
        }
    }
}

int is_empty_string(char *str, char *delim)
{
    for (int i = 0; str[i]; i++) {
        if (!my_strchr(delim, str[i]))
            return 0;
    }
    return 1;
}

char **my_str_to_word_array_new(char *str, char *delim)
{
    int word_index = 0;
    char **res;

    if (!str || is_empty_string(str, delim))
        return NULL;
    res = malloc((count_words(str, delim) + 1) * sizeof(char *));
    for (int word_length = 0; *str;) {
        while (*str && my_strchr(delim, *str))
            str++;
        word_length = word_lenth(str, delim);
        if (word_length == 0)
            break;
        res[word_index] = my_strndup(str, word_length);
        str += word_length;
        word_index++;
    }
    res[word_index] = NULL;
    extract_quoted_text(&res);
    return res;
}
