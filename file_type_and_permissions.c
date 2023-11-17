/*
** EPITECH PROJECT, 2023
** B-PSU-100-LYN-1-1-myls-florian.reynaud
** File description:
** file_type_and_permissions
*/
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <pwd.h>
#include <grp.h>
#include "include/my.h"

char get_file_type(struct stat *sb)
{
    switch (sb->st_mode & __S_IFMT) {
        case __S_IFBLK:
            return 'b';
        case __S_IFCHR:
            return 'c';
        case __S_IFDIR:
            return 'd';
        case __S_IFIFO:
            return 'p';
        case __S_IFLNK:
            return 'l';
        case __S_IFREG:
            return 'f';
        case __S_IFSOCK:
            return 's';
        default:
            return 'u';
        }
}

static int get_file_ow_permission(struct stat *sb)
{
    int perm = 0;

    if (sb->st_mode & S_IRUSR)
        perm += 4;
    if (sb->st_mode & S_IWUSR)
        perm += 2;
    if (sb->st_mode & S_IXUSR)
        perm += 1;
    return perm;
}

static int get_file_gr_permission(struct stat *sb)
{
    int perm = 0;

    if (sb->st_mode & S_IRGRP)
        perm += 4;
    if (sb->st_mode & S_IWGRP)
        perm += 2;
    if (sb->st_mode & S_IXGRP)
        perm += 1;
    return perm;
}

static int get_file_ot_permission(struct stat *sb)
{
    int perm = 0;

    if (sb->st_mode & S_IROTH )
        perm += 4;
    if (sb->st_mode & S_IWOTH )
        perm += 2;
    if (sb->st_mode & S_IXOTH )
        perm += 1;
    return perm;
}

int get_file_permissions(struct stat *sb)
{
    int perm = 0;

    perm += get_file_ow_permission(sb) * 100;
    perm += get_file_gr_permission(sb) * 10;
    perm += get_file_ot_permission(sb);
    return perm;
}

static int put_file_permission(int perm)
{
    switch (perm){
        case 0:
            return my_putstr("---");
        case 1:
            return my_putstr("--x");
        case 2:
            return my_putstr("-w-");
        case 3:
            return my_putstr("-wx");
        case 4:
            return my_putstr("r--");
        case 5:
            return my_putstr("r-x");
        case 6:
            return my_putstr("rw-");
        case 7:
            return my_putstr("rwx");
    }
}

void put_file_permissions(struct stat *sb)
{
    int perm = get_file_permissions(sb);

    put_file_permission(perm / 100);
    put_file_permission((perm / 10) % 10);
    put_file_permission(perm % 10);
}

void put_file_is_directory(struct stat *sb)
{
    char type = get_file_type(sb);

    if (type != 'f' && type != 'u'){
        my_putchar(type);
    } else {
        my_putchar('-');
    }
}

void put_file_ow_gr(struct stat *sb)
{
    struct passwd *pw = getpwuid(sb->st_uid);
    struct group  *gr = getgrgid(sb->st_gid);

    my_putstr(pw->pw_name);
    my_putchar(' ');
    my_putstr(gr->gr_name);
}
