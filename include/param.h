/*
** EPITECH PROJECT, 2023
** B-PSU-100-LYN-1-1-myls-florian.reynaud
** File description:
** param
*/

#ifndef PARAM_H_
    #define PARAM_H_

struct parameters {
    int a;
    int l;
    int r_maj;
    int d;
    int r;
    int t;
};

struct parameters create_param(int ac, char **av);

#endif /* !PARAM_H_ */
