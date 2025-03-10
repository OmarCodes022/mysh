/*
** EPITECH PROJECT, 2024
** Piscine jour 7
** File description:
** My Library - IO
*/

#include <myio.h>
#include <stdlib.h>
#include <unistd.h>

static void my_putprint(char c)
{
    char print_char = 32 <= c && c <= 126 ? c : '.';

    my_putchar(print_char);
}

static unsigned int get_number_size(unsigned int number)
{
    unsigned int result = 0;

    if (number == 0)
        return 1;
    while (number > 0) {
        number /= 16;
        result++;
    }
    return result;
}

static void fill_padding(char padding_char, unsigned int quantity)
{
    char *buffer;

    if (quantity == 0)
        return;
    buffer = malloc(quantity * sizeof(char));
    for (unsigned int i = 0; i < quantity; i++)
        buffer[i] = padding_char;
    write(1, buffer, quantity);
    free(buffer);
}

static void put_hex_recurse(unsigned int number)
{
    const char *hex_base = "0123456789abcdef";

    if (number == 0)
        return;
    put_hex_recurse(number / 16);
    my_putchar(hex_base[number % 16]);
}

static void put_hex(unsigned int number)
{
    if (number == 0) {
        my_putchar('0');
        return;
    }
    put_hex_recurse(number);
}

static void put_character_bytes(const char *str,
    unsigned int char_index, int size)
{
    unsigned int current = 0;

    for (; current < 16 && char_index + current < size; current++) {
        if (current % 2 == 0)
            my_putchar(' ');
        fill_padding('0', 2 - get_number_size(str[char_index + current]));
        put_hex(str[char_index + current]);
    }
    fill_padding(' ', 40 - ((current << 1) + (current >> 1)));
    if (current % 2 == 0)
        my_putchar(' ');
}

static unsigned int put_printable_characters(const char *str,
    unsigned int char_index, int size)
{
    unsigned int current = 0;

    for (; current < 16 && char_index + current < size; current++)
        my_putprint(str[char_index + current]);
    fill_padding('.', 16 - current);
    return current;
}

int my_showmem(char const *str, int size)
{
    unsigned int max_lines = (size / 16) + 1;
    unsigned int char_index = 0;
    unsigned int current;

    if (str == NULL || size <= 0)
        return 0;
    for (unsigned int line = 0; line < max_lines; line++) {
        fill_padding('0', 8 - get_number_size(char_index));
        put_hex(char_index);
        my_putchar(':');
        put_character_bytes(str, char_index, size);
        char_index += put_printable_characters(str, char_index, size);
        my_putchar('\n');
    }
    return 0;
}
