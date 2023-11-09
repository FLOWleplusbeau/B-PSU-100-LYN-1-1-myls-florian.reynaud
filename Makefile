##
## EPITECH PROJECT, 2023
## B-PSU-100-LYN-1-1-bsmyls-florian.reynaud
## File description:
## Makefile
##

SRC =	file_type_and_permissions.c	\
	file_array.c	\
	recursive_dir.c	\
	ls.c	\
	param.c	\

LIB_SRC	=	my_printf/my_printf.c	\
	my_printf/flags/do_flag_e.c	\
	my_printf/put/my_put_float.c	\
	my_printf/put/my_putnbr_base.c	\
	my_printf/put/my_put_nbr.c	\
	my_printf/put/my_putchar.c	\
	my_printf/put/my_putstr.c	\
	my_printf/utility/my_strlen.c	\
	my_printf/utility/my_strncpy.c	\
	my_printf/check/is_special_char.c	\
	my_printf/utility/my_str_add.c	\
	my_printf/utility/give_flag.c	\
	my_printf/put/put_l.c	\
	my_printf/flags/do_flag.c	\
	my_printf/flags/do_flags.c	\
	my_printf/check/my_char_is_num.c	\
	my_printf/check/my_char_is_in_str.c	\
	my_printf/flags/do_flag_base.c	\
	my_printf/utility/give_nb_char.c	\
	my_printf/utility/my_getnbr.c	\
	my_printf/utility/give_precision.c	\
	my_printf/length_put/length_put.c	\
	my_printf/length_put/length_putnbr_base.c	\
	my_printf/utility/fill_flag.c	\
	my_printf/utility/get_attribut.c	\
	my_printf/put/put_operator.c	\
	my_printf/length_put/length_put_float.c	\
	my_printf/length_put/length_flag_e.c	\
	my_printf/flags/do_flag_f.c	\
	my_printf/flags/do_flag_g.c	\
	my_printf/flags/do_flag_n.c	\
	my_printf/utility/get_length_modifier.c	\
	my_printf/flags/do_flag_d.c	\
	my_printf/flags/do_flag_percent.c	\
	my_printf/flags/do_flag_x.c	\
	my_printf/flags/do_flag_x_maj.c	\
	my_printf/flags/do_flag_p.c	\
	my_printf/flags/do_flag_u.c	\
	lib/my/my_putstr_error.c	\
	lib/my/my_strcat.c	\
	lib/my/my_strcpy.c	\
	lib/my/my_put_line.c	\
	lib/my/my_putstr_i.c	\
	lib/my/my_strdup.c	\
	lib/my/my_strcmp.c	\
	lib/my/my_strlowcase.c	\

OBJ =	$(SRC:.c=.o)

LIB_OBJ	=	$(LIB_SRC:.c=.o)

LIB_NAME	=	libmy.a

all:	make_lib	compile

compile:
	gcc -g3 $(SRC) -o my_ls -L./ -lmy

make_lib:	$(LIB_OBJ)
	ar	rc	$(LIB_NAME)	$(LIB_OBJ)

clean:
	rm -f $(LIB_OBJ)

fclean:	clean
	rm -f	$(LIB_NAME)
	rm -f my_ls

re:	fclean	make_lib	compile
