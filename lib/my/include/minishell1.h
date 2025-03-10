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
int my_exec(char **args, env_variables_t env_variab);
int handle_builtins(char **arg, env_variables_t env_variab, int *status);
int count_env_lines(char **env);
void handle_bin_commands(char **arg, char **env);
void handle_executable(char **arg, char **env);
void write_to_stderr(char *command);

#endif /* !MINISHELL1_H_ */
