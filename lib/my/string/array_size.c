/*
** EPITECH PROJECT, 2025
** array_size.c
** File description:
** returns the size of an array
*/

int array_size(char **array)
{
    int size;

    for (size = 0; array[size]; size++);
    return size;
}
