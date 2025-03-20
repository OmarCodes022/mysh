##
## EPITECH PROJECT, 2024
## Piscine - Mylib
## File description:
## Fichier make pour générer le fichier libmy.a
##

CC=gcc

DEBUG_OPTION=ggdb

NAME=libmy.a

SRC_FILES = string/my_revstr.c				\
			string/my_sort_word_array.c 	\
			string/my_strcapitalize.c 		\
			string/my_strcat.c 				\
			string/my_strcmp.c 				\
			string/my_strcpy.c 				\
			string/my_strdup.c 				\
			string/my_str_isalpha.c 		\
			string/my_str_islower.c 		\
			string/my_str_isnum.c 			\
			string/my_str_isprintable.c 	\
			string/my_str_isupper.c 		\
			string/my_strlen.c 				\
			string/my_strlowcase.c 			\
			string/my_strncat.c 			\
			string/my_strncmp.c 			\
			string/my_strncpy.c 			\
			string/my_strstr.c 				\
			string/my_strupcase.c 			\
			string/my_str_fill_uint.c 		\
			string/my_str_replace.c 		\
			string/my_str_prepend.c 		\
			string/my_str_cat_new.c			\
			string/my_str_cpy_new.c			\
			string/my_str_to_word_array.c	\
			string/display_list.c			\
			string/free_array.c 			\
			string/my_str_to_word_array_new.c \
			string/my_strchr.c 				\
			string/my_strndup.c 			\
			string/array_size.c 			\
			string/my_strpbrk.c 			\
			io/my_printf.c 					\
			io/my_printf_get_conversion.c 	\
			io/my_printf_length_modifier.c 	\
			io/my_printf_int_args.c			\
			io/my_printf_uint_args.c		\
			io/my_printf_char_flags.c 		\
			io/my_printf_int_flags.c 		\
			io/my_printf_hex_flags.c 		\
			io/my_printf_float_flags.c 		\
			io/my_fill_padding.c 			\
			io/my_putchar.c 				\
			io/my_put_nbr.c 				\
			io/my_put_uint_base.c 			\
			io/my_putstr.c 					\
			io/my_showstr.c 				\
			io/my_showmem.c 				\
			io/my_show_word_array.c 		\
			io/my_getline.c 				\
			int/my_compute_power_rec.c 		\
			int/my_compute_square_root.c 	\
			int/my_find_prime_sup.c 		\
			int/my_getnbr.c 				\
			int/my_isneg.c 					\
			int/my_is_prime.c 				\
			int/my_sort_int_array.c 		\
			int/my_swap.c 					\
			int/my_signed_nb_length.c 		\
			int/my_unsigned_nb_length.c 	\
			int/my_float_nb_length.c 		\
			int/my_uint_to_str.c 			\
			int/my_int_to_str.c 			\
			float/my_float_abs.c 			\
			float/my_float_is_valid.c 		\
			float/my_float_single_int.c 	\
			float/my_float_to_str.c 		\
			float/my_float_isneg.c 			\
			float/my_float_get_exp_2.c 		\
			float/my_float_get_exp_10.c 	\
			float/my_float_to_str_sci.c 	\
			float/my_float_to_hex_repr.c 	\
			float/my_get_float.c			\
			math/my_log_positive.c 			\
			math/my_log.c 					\
			math/my_pow.c 					\
			math/my_max.c 					\
			std/my_calloc.c 				\
			std/my_realloc.c				\
			sfml/create_frame_buffer.c	\
			sfml/frame_buffer_destroy.c	\
			sfml/frame_buffer_drawsquare.c \
			sfml/analyze_events.c \
			sfml/manage_mouse_click.c \
			sfml/sfml_helper_funcs.c

OBJ_FILES = $(notdir $(SRC_FILES:.c=.o))

INCLUDE_DIR = include

all: $(NAME)

$(NAME):
	@$(CC) -g -c $(SRC_FILES) -I./$(INCLUDE_DIR)
	@ar rc $(NAME) $(OBJ_FILES)

clean:
	@rm -f $(OBJ_FILES)

fclean: clean
	@rm -f $(NAME)
	@rm -rf ./**/*~
	@rm -rf ./**/*#

re: fclean all
