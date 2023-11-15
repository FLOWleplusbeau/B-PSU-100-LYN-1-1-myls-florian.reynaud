/*
** EPITECH PROJECT, 2023
** B-CPE-100-LYN-1-1-cpoolday04-max.robert
** File description:
** my_putstr
*/
#include "../include/my.h"

static int char_isprintable(char c)
{
    if (c >= 33 && c <= 126){
        return (1);
    }
    return (0);
}

int my_putstr(char const *str)
{
    char j = *str;
    int k = 0;

    while (j != '\0'){
        j = str[k];
        k = k + 1;
        if (char_isprintable(j) || j == '\n'){
            my_putchar(j);
        }
    }
}
