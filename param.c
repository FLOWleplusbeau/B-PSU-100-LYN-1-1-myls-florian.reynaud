/*
** EPITECH PROJECT, 2023
** B-PSU-100-LYN-1-1-myls-florian.reynaud
** File description:
** param
*/
#include "include/param.h"
#include "include/my.h"

static void fill_param(struct parameters *my_param, char *str)
{
    for (int i = 0; str[i] != '\0'; i++){
        switch (str[i]){
            case 'a':
                my_param->a = 1;
                break;
            case 'l':
                my_param->l = 1;
                break;
            case 'R':
                my_param->r_maj = 1;
                break;
            case 't':
                my_param->t = 1;
                break;
            case 'r':
                my_param->r = 1;
                break;
        }
    }
}

struct parameters create_param(int ac, char **av)
{
    struct parameters my_param;

    my_param.a = 0;
    my_param.l = 0;
    my_param.r_maj = 0;
    my_param.d = 0;
    my_param.r = 0;
    my_param.t = 0;
    for (int i = 0; i < ac; i++){
        if (av[i][0] == '-'){
            fill_param(&my_param, av[i]);
        }
    }
    return my_param;
}
