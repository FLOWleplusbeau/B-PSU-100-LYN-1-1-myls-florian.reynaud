/*
** EPITECH PROJECT, 2023
** B-PSU-100-LYN-1-1-myls-florian.reynaud
** File description:
** my_putstr_i
*/

#include <unistd.h>

int my_putstr_i(char const *str, int i)
{
    for (int j = 0; str[j] != '\0' && j <= i; j++) {
        write(1, &str[j], 1);
    }
}
