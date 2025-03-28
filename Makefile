##
## EPITECH PROJECT, 2024
## MakeFile
## File description:
## Makefile for minishell1
##

LIB_NAME = my
LIB_FILE = lib$(LIB_NAME).a
LIB_DIR = lib/$(LIB_NAME)
bin_name = mysh
SOURCES = src/main.c														\
			src/exec/my_exec.c												\
			src/exec/build_bin_path.c 										\
			src/exec/handle_commands.c 										\
			src/exec/builtins/handle_builtins.c 							\
			src/exec/builtins/builtin_cd.c 									\
			src/exec/builtins/setenv.c 										\
			src/exec/builtins/unsetenv.c 									\
			src/exec/builtins/builtin_exit.c 								\
			src/parse_input/handle_input.c 									\
			src/parse_input/error_handling_input.c 							\
			src/parse_input/split_input.c 									\
			src/parse_input/linked_list/populate_cmds_linked_list.c 		\
			src/parse_input/linked_list/linked_list.c 						\
			src/parse_input/linked_list/redir_state.c 						\
			src/parse_input/linked_list/find_operator.c 					\
			src/parse_input/linked_list/find_redirtion.c 					\
			src/parse_input/linked_list/print_linked_list.c 				\
			src/handle_streams/handle_operators.c 							\
			src/handle_streams/redir_streams.c 								\
			src/handle_streams/handle_redirections/handle_redirections.c 	\
			src/handle_streams/handle_redirections/input_redir.c 			\
			src/handle_streams/handle_redirections/output_redir.c 			\

all: $(LIB_FILE)

$(LIB_FILE):
	@make -s -C $(LIB_DIR)
	@gcc -o $(bin_name) $(SOURCES) -I./lib/my/include -L./lib/my -lmy -lm
	@make -s -C $(LIB_DIR) clean

style: fclean
	@coding-style . 1>temp~
	@cat temp~ | grep "coding style error" \
		| cut -d")" -f1 | tr -d "\n" && echo ")"
	@cat temp~ | grep "coding style error" | sed "s/r,/r@/g" \
		| cut -d"," -f2 | sed "s/@/,/g" | cut -c 2-
	@echo "-------------------------"
	@cat coding-style-reports.log | grep -v "temp~"|| true
	@rm -f temp~

clean:
	@make -s -C $(LIB_DIR) clean
	@rm -f coding-style-reports.log

fclean:	clean
	@make -s -C $(LIB_DIR) fclean
	@rm -f $(LIB_FILE)
	@rm -f $(bin_name)

debug: fclean
	@make -s -C $(LIB_DIR)
	@gcc -g -o $(bin_name) $(SOURCES) -I./lib/my/include -L./lib/my -lmy -lm
	@make -s -C $(LIB_DIR) clean

re:	fclean all
