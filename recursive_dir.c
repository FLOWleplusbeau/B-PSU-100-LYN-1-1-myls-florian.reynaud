/*
** EPITECH PROJECT, 2023
** B-PSU-100-LYN-1-1-myls-florian.reynaud
** File description:
** recursive_dir
*/
#include <sys/stat.h>
#include "include/ls.h"
#include "include/my.h"

void recursive_dir(const char *dir, char **files, int nb_file,
    struct parameters *param)
{
    struct stat sb;
    char path[256];

    for (int i = 0; i < nb_file; i++){
        my_strcpy(path, dir);
        if (dir[my_strlen(dir) - 1] != '/')
            my_strcat(path, "/");
        my_strcat(path, files[i]);
        if (lstat(path, &sb) == -1)
            return;
        if (get_file_type(&sb) == 'd' && files[i][0] != '.'){
            my_putchar('\n');
            list_dir(path, param);
        }
    }
}
