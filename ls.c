/*
** EPITECH PROJECT, 2023
** B-PSU-100-LYN-1-1-myls-florian.reynaud
** File description:
** ls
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

static int get_file_size(const char *dir, struct dirent *file)
{
    int size = 0;
    struct stat sb;
    char *path = malloc(256);

    path = my_strcpy(path, dir);
    path = my_strcat(path, file->d_name);
    lstat(path, &sb);
    size = sb.st_blocks;
    free(path);
    return size;
}

static void put_dir_size(const char *dir, struct parameters *param)
{
    DIR *dirp = opendir(dir);
    struct dirent *file = readdir(dirp);
    int size = 0;

    while (file != NULL){
        if (file->d_name[0] != '.' || param->a == 1){
            size += get_file_size(dir, file);
        }
        file = readdir(dirp);
    }
    my_putstr("total: ");
    my_put_nbr(size / 2);
    my_putchar('\n');
    closedir(dirp);
}

static void put_file_long(char *name, struct parameters *param,
    struct stat *sb)
{
    if (name[0] != '.' || param->a == 1){
        put_file_is_directory(sb);
        put_file_permissions(sb);
        my_putchar(' ');
        my_put_nbr(sb->st_nlink);
        my_putchar(' ');
        put_file_ow_gr(sb);
        my_putchar(' ');
        my_put_nbr(sb->st_size);
        my_putchar(' ');
        my_putstr_i(ctime(&sb->st_mtime), 15);
        my_putchar(' ');
        my_putstr(name);
        my_putchar('\n');
    }
}

static void put_file(const char *dir, char *name,
    struct parameters *param)
{
    struct stat sb;
    char path[256];

    my_strcpy(path, dir);
    my_strcat(path, "/");
    my_strcat(path, name);
    lstat(path, &sb);
    if (param->l == 1){
        put_file_long(name, param, &sb);
    } else {
        if (name[0] != '.' || param->a == 1){
            my_putstr(name);
            my_putstr("\n");
        }
    }
}

static void put_dir(const char *dir, char **files, int nb_file,
    struct parameters *param)
{
    if (param->l == 1){
        put_dir_size(dir, param);
    }
    for (int i = 0; i < nb_file; i++){
        put_file(dir, files[i], param);
    }
    if (param->l == 0){
        my_putchar('\n');
    }
}

void list_dir(const char *dir, struct parameters *param)
{
    DIR *dirp = opendir(dir);
    struct dirent *lecture = readdir(dirp);
    int nb_file = get_nb_file(dir);
    char *files[nb_file + 1];

    for (int i = 0; lecture != NULL; i++){
        files[i] = lecture->d_name;
        lecture = readdir(dirp);
    }
    sort_file_array(files, nb_file, param, dir);
    if (param->r_maj == 1)
        my_printf("%s: \n", dir);
    put_dir(dir, files, nb_file, param);
    if (param->r_maj == 1)
        recursive_dir(dir, files, nb_file, param);
    closedir(dirp);
}

int test_error_dir(const char *dir)
{
    DIR *dirp = opendir(dir);

    if (dirp == NULL){
        my_putstr_error("ls: impossible d'accéder à '");
        my_putstr_error(dir);
        my_putstr_error("': Aucun fichier ou dossier de ce type\n");
        return (1);
    }
    return (0);
}

int do_ls(const char *dir, struct parameters *param)
{
    int error = test_error_dir(dir);

    if (error == 1)
        return (1);
    list_dir(dir, param);
    return (0);
}

int main(int ac, char **av)
{
    struct parameters param = create_param(ac, av);
    char *dir[100];
    int size = 0;
    int error = 0;

    for (int i = 1; i < ac; i++){
        if (av[i][0] != '-'){
            dir[size] = av[i];
            size++;
        }
    }
    for (int i = 0; i < size; i++){
        error = do_ls(dir[i], &param);
    }
    if (size == 0)
        error = do_ls(".", &param);
    if (error != 0)
        exit(84);
    exit(0);
}
