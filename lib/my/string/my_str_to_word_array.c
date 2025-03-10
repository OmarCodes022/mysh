/*
** EPITECH PROJECT, 2024
** my_str_to_word_array.c
** File description:
** takes a str and gives an array fo words
*/

#include <mystring.h>
#include <stdlib.h>

static char **generate_str_word_array(char *str, char **res, int char_id)
{
    char *current = str;
    int word_id = 0;

    while (*current != '\0') {
        if (*current == ' ' || *current == '\t') {
            current++;
            continue;
        }
        res[word_id] = malloc(1000 * sizeof(char));
        while (!(*current == '\t' || *current == ' ') && *current != '\0') {
            res[word_id][char_id] = *current;
            current++;
            char_id++;
        }
        res[word_id][char_id] = '\0';
        (word_id)++;
        char_id = 0;
    }
    res[word_id] = NULL;
    return res;
}

char **my_str_to_word_array(char *str)
{
    char **res;
    int char_id;

    if (!str || *str == '\0')
        return NULL;
    res = malloc(10000 * sizeof(char *));
    char_id = 0;
    return generate_str_word_array(str, res, char_id);
}
