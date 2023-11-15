/*
** EPITECH PROJECT, 2023
** B-PSU-100-LYN-1-1-myls-florian.reynaud
** File description:
** file_array
*/
#include <stdlib.h>
#include <sys/types.h>
#include <dirent.h>
#include "include/my.h"
#include "include/param.h"
#include <sys/stat.h>
#include <stdio.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>
#include "include/ls.h"

int get_nb_file(const char *dir)
{
    DIR *dirp = opendir(dir);
    struct dirent *file = readdir(dirp);
    int nb = 0;

    while (file != NULL){
        nb++;
        file = readdir(dirp);
    }
    closedir(dirp);
    return nb;
}

static void name_sort_step(char **files, int to_sort_size)
{
    char *tmp = NULL;

    for (int j = 0; j < to_sort_size; j++){
        if (my_strcmp(files[j], files[j + 1]) > 0){
            tmp = files[j];
            files[j] = files[j + 1];
            files[j + 1] = tmp;
        }
    }
}

static void get_file_path(char *path, const char *dir, char *file_name)
{
    my_strcpy(path, dir);
    my_strcat(path, "/");
    my_strcat(path, file_name);
}

static void time_sort_step(char **files, int to_sort_size, const char *dir)
{
    char *tmp = NULL;
    struct stat sb1;
    struct stat sb2;
    char path1[256];
    char path2[256];

    for (int j = 0; j < to_sort_size; j++){
        get_file_path(path1, dir, files[j]);
        get_file_path(path2, dir, files[j + 1]);
        lstat(path1, &sb1);
        lstat(path2, &sb2);
        if (sb1.st_mtime < sb2.st_mtime){
            tmp = files[j];
            files[j] = files[j + 1];
            files[j + 1] = tmp;
        }
    }
}

static void rev_char_array(char *array[], int arra_size)
{
    char *temp;
    int j = arra_size - 1;

    for (int i = 0; i < j; i++) {
        temp = array[i];
        array[i] = array[j];
        array[j] = temp;
        j--;
    }
}

void sort_file_array(char **files, int array_size, struct parameters *param,
    const char *dir)
{
    int to_sort_size = array_size - 1;

    for (int i = 0; to_sort_size > 0; i++){
        if (param->t == 1)
            time_sort_step(files, to_sort_size, dir);
        else
            name_sort_step(files, to_sort_size);
        to_sort_size -= 1;
    }
    if (param->r == 1)
        rev_char_array(files, array_size);
}
