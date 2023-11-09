/*
** EPITECH PROJECT, 2023
** B-PSU-100-LYN-1-1-myls-florian.reynaud
** File description:
** ls
*/
#include <stdlib.h>
#include <sys/stat.h>
#include "param.h"

#ifndef LS_H_
    #define LS_H_

char get_file_type(struct stat *sb);
int get_file_permissions(struct stat *sb);
void put_file_permissions(struct stat *sb);
void put_file_is_directory(struct stat *sb);
void put_file_ow_gr(struct stat *sb);
struct dirent **create_file_array(const char *dir);
void sort_file_array(char **files, int array_size, struct parameters *param,
    const char *dir);
int get_nb_file(const char *dir);
void recursive_dir(const char *dir, char **files, int nb_file,
    struct parameters *param);
void list_dir(const char *dir, struct parameters *param);

#endif /* !LS_H_ */
