/*
** EPITECH PROJECT, 2025
** minishell1.h
** File description:
** header file for minishell1
*/

#ifndef MINISHELL1_H_
    #define MINISHELL1_H_
    #define _GNU_SOURCE

typedef struct {
    char **HOME;
    char **OLDPWD;
    char ***env;
} env_variables_t;

typedef struct {
    char command[50];
    int (*handle_the_builtin)(char **arg, env_variables_t env_variab);
} builtin_commands_t;

char *parse_env(char *variable, char **env);
int handle_unsetenv(char **arg, env_variables_t env_variab);
int handle_setenv(char **arg, env_variables_t env_variab);
int handle_cd(char **arg, env_variables_t env_variab);
int my_exec(char **arg, env_variables_t env_variab, int *fds);
int handle_builtins(char **arg, env_variables_t env_variab, int *status);
int count_env_lines(char **env);
void handle_bin_commands(char **arg, char **env);
void handle_executable(char **arg, char **env);
void write_to_stderr(char *command);
int handle_input(char **args, env_variables_t env_variab);
int handle_redirections(int special_arg_index, char ***args,
    env_variables_t env_variab, int *fds);
void handle_command(char **arg, env_variables_t env_variab);
int handle_segv(int status);

#endif /* !MINISHELL1_H_ */
