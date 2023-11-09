/*
** EPITECH PROJECT, 2023
** B-PSU-100-LYN-1-1-myls-florian.reynaud
** File description:
** my_put_line
*/
#include <unistd.h>

int my_put_line(char const *str)
{
    for (int i = 0; str[i] != '\0' && str[i] != '\n'; i++) {
        write(1, &str[i], 1);
    }
}
