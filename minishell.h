/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 20:23:44 by aschalh           #+#    #+#             */
/*   Updated: 2025/06/13 11:29:04 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
#define MINISHELL_H

#include <limits.h>
#include <readline/history.h>
#include <readline/readline.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

extern int g_exit_status;

// Token types
typedef enum s_type_token
{
	TOKEN_WORD,
	TOKEN_PIPE,
	TOKEN_REDI_IN,
	TOKEN_REDI_OUT,
	TOKEN_REDI_APPEND,
	TOKEN_REDI_HEREDOC
} t_type_token;
// Token structure - node in linked list
typedef struct s_token
{
	t_type_token type;
	char *value;
	int was_quoted;
	struct s_token *next;
} t_token;
 // struct type dyal redirection
typedef enum e_redir_type 
{
    REDIR_INPUT = 0,
    REDIR_OUTPUT,
    REDIR_APPEND,
    REDIR_HEREDOC
}   t_redir_type;

// structure type builtins
typedef enum s_builtins_type
{
	NOT_BUILTIN,
	BUILTIN_ECHO,
	BUILTIN_CD,
	BUILTIN_PWD,
	BUILTIN_EXPORT,
	BUILTIN_UNSET,
	BUILTIN_ENV,
	BUILTIN_EXIT
} t_builtins_type;

// Structure jdida dial redirection
typedef struct s_redirection 
{
    char *filename;
	t_redir_type type;
	int heredoc_quoted; // for heredoc
    struct s_redirection *next;
} t_redirection;

// struct deyal command
typedef struct s_command
{
	char **args;
	int is_builtin;
	int has_heredoc;
	t_builtins_type builtin_type;
	t_redirection *redirections; // linked list dial kol redirections
	struct s_command *next;
} t_command;
// struct deyal pipe
typedef struct s_pipeline
{
	t_command *commands;
	int cmd_count;
} t_pipeline;

// main.c
int withspace(char *line);
void free_tokens(t_token *head);

// lexer.c
t_token *create_new_token(t_type_token type, char *value);
t_token *lexer(const char *input);
char *handle_quotes(const char *input, int *i, int *error);
t_token *mixed_word(const char *input, int *i, int *error);
void skip_spaces(const char *input, int *i);
t_token *get_next_token(const char *input, int *i, int *error);
char *get_next_part(const char *input, int *i, int *error);

// utils
char *ft_substr(char const *s, unsigned int start,
				size_t len);
char *ft_strdup(const char *s1);
size_t ft_strlen(const char *s);
char *ft_strjoin(char const *s1, char const *s2);
int ft_isalnum(int c);
char *ft_itoa(int n);
char *ft_strchr(const char *s, int c);
int ft_isspace(int c);
int ft_isalpha(int c);
int ft_strcmp(const char *s1, const char *s2);
int ft_strncmp(const char *s1, const char *s2, size_t n);
int ft_strisspace(const char *str);

// for test
void print_tokens(t_token *head);
void debugger(t_command *cmd);

// expand
char *var_value(const char *str, int *var_len);
int append_string_safe(char *dest, int *j, const char *src, int max_size);
void expand_dollar(const char *input, int *i, char *result, int *j, int max_size);
char *expand_variable(char *str, int mode);

// heredoc
void parse_heredoc(t_token *tokens, t_command *cmd);

// bultins
t_builtins_type builtins_type(char *cmd);
void parse_builtins(t_command *cmd);

// command
t_command *create_empty_cmd(void);
int count_tokens(char **tokens);
int copy_args(t_command *cmd, char **tokens);

// redirection
bool redirection(char *token);
void handle_redirection(t_command *cmd, char **tokens);
int count_just_args(char **tokens);
void copy_args_skip_redir(t_command *cmd, char **tokens);
void free_redirections(t_redirection *redirections);

// pipeline
t_pipeline *create_pipe(void);
void add_cmd_to_pipe(t_pipeline *pipe, t_command *cmd);
char **ft_split_pipes(char *input, int *pipe_count);
t_pipeline *parse_pipe_complete(char *input);
void free_cmd(t_command *cmd);
void free_pipeline(t_pipeline *pipe);
void free_cmd(t_command *cmd);

// main_parsing.c
void free_token(t_token *tokens);
char **token_to_string_array(t_token *tokens);
t_command *parse_complete_cmd(char *sigment);
void free_2d_array(char **arr);

//synatx error
int is_operator(t_token *token);
int is_redirection(t_token *token);
int check_syntax_error(t_token *tokens);

#endif
