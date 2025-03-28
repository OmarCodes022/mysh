/*
** EPITECH PROJECT, 2025
** minishell1.h
** File description:
** Header file for mysh
*/

#ifndef MINISHELL1_H_
    #define MINISHELL1_H_
    #define _GNU_SOURCE
    #include <stdbool.h>

/* ========================================================================= */
/*                               🧱 STRUCTURES                               */
/* ========================================================================= */

// ---- Environment variables structure
typedef struct {
    char **HOME;
    char **OLDPWD;
    char ***env;
} env_variables_t;

// ---- Operators (|, &&, ||, ;)
typedef enum {
    NONE,            // none
    PIPE,            // |
    AND_IF,          // &&
    OR_IF,           // ||
    SEMI_COLUMN,     // ;
} operators_t;

// ---- Redirection types
typedef enum {
    REDIR_NONE,      // No redirection
    REDIR_OUT,       // >
    REDIR_APPEND,    // >>
    REDIR_IN,        // <
    REDIR_HERE_DOC,  // <<
    REDIR_OUT_FORCE, // >>|
    REDIR_OUT_ERR,   // >&
    REDIR_IN_DUP,    // <&
    REDIR_HERE_STR,  // <<< (heredoc string input)
    REDIR_ERR,       // If Ambiguous input (echo hello > out1 > out2)
} redirections_t;

// ---- Operator mapping
typedef struct {
    const char *symbol;
    operators_t type;
} operators_map_t;

// ---- Redirection mapping
typedef struct {
    const char *symbol;
    redirections_t type;
} redir_entry_t;

typedef struct commands_s commands_t;

// ---- Builtin function map
typedef struct {
    char command[50];
    int (*handle_the_builtin)(commands_t *commands,
        env_variables_t env_variab);
} builtin_commands_t;

// ---- Redirection handler mapping
typedef struct {
    redirections_t type;
    void (*redir_func_t)(commands_t *commands,
        env_variables_t env_varibales);
} redir_handler_t;

// ---- Main command structure (linked list node)
typedef struct commands_s {
    char **array;
    int fds[2];
    operators_t operators;
    redirections_t input_redir;
    redirections_t output_redir;
    char *input_file;
    char *output_file;
    struct commands_s *next;
    struct commands_s *prev;
} commands_t;

// ---- Command parsing context
typedef struct {
    int start;
    int index;
    char **args;
    commands_t *head;
    commands_t *curr;
    redirections_t redir_in;
    redirections_t redir_out;
    char *file_in;
    char *file_out;
} parse_ctx_t;

/* ========================================================================= */
/*                             🔠 ENVIRONMENT                                */
/* ========================================================================= */

char *parse_env(char *variable, char **env);
int handle_setenv(commands_t *commands, env_variables_t env_variab);
int handle_unsetenv(commands_t *commands, env_variables_t env_variab);

/* ========================================================================= */
/*                             🏠 BUILTINS                                   */
/* ========================================================================= */

int handle_builtins(commands_t *commands,
    env_variables_t env_variab, int *status);
int handle_cd(commands_t *commands, env_variables_t env_variab);
int handle_exit(commands_t *commands, env_variables_t env_variab, int status);

/* ========================================================================= */
/*                             📥 INPUT / PARSING                            */
/* ========================================================================= */

int handle_input(char **args, env_variables_t env_variab);
char **tokenize_input(char **args);
commands_t *create_node(char **cmd);
commands_t *populate_cmds_linked_list(char **args_array);
void handle_operator(parse_ctx_t *ctx);
void set_redir_state(parse_ctx_t *ctx, char *symbol, char *target);
void reset_redir_state(parse_ctx_t *ctx);

// ---- Redirection / Operator analysis
operators_t check_op(const char *redir);
redirections_t check_redir(const char *redir);
bool is_redirection(char *arg);
bool redirection_requires_file(redirections_t type);
bool is_input_redir(redirections_t type);
bool is_output_redir(redirections_t type);

// ---- Validation & Debugging
int invalid_input(commands_t *commands);
void display_cmd_list(commands_t *head);

/* ========================================================================= */
/*                           🚀 EXECUTION FLOW                               */
/* ========================================================================= */

int my_exec(commands_t *commands, env_variables_t env_variab);
void handle_command(commands_t *cmd, env_variables_t env_variab);
char *build_bin_path(char *command, char **env);
int handle_segv(int status);
void write_to_stderr(char *command);

/* ========================================================================= */
/*                       🔄 REDIRECTION / PIPE HANDLING                      */
/* ========================================================================= */

void backup_fds(int *tmp_in, int *tmp_out, commands_t *commands);
void redirect_streams(commands_t *commands, env_variables_t env_variab);
void restore_fds(int tmp_in, int tmp_out, commands_t *commands);

// ---- Operator handling functions
void setup_pipes(commands_t *commands);
void handle_and_if(commands_t *commands, env_variables_t env_var, int status);
void handle_or_if(commands_t *commands, env_variables_t env_var, int status);
void semi_coulmn(commands_t *commands, env_variables_t env_variab);

// ---- Redirection handling functions
void handle_file_redirections(commands_t *cmd, env_variables_t env_variab);

void handle_input_redir(commands_t *cmd, env_variables_t env_variab);
void handle_heredoc_redir(commands_t *cmd, env_variables_t env_variab);

void handle_output_redir(commands_t *cmd, env_variables_t env_variab);
void handle_append_redir(commands_t *cmd, env_variables_t env_variab);

/* ========================================================================= */
/*                                🧼 CLEANUP                                 */
/* ========================================================================= */

void clean_child_when_error(commands_t *cmd, env_variables_t env_variabs);
void free_nodes_content(commands_t *commands);
void free_nodes_linked_list(commands_t *commands);

#endif /* !MINISHELL1_H_ */
