/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: narah <narah@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 20:23:44 by aschalh           #+#    #+#             */
/*   Updated: 2025/08/08 18:21:50 by narah            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "get_next_line/get_next_line.h"
# include <errno.h>
# include <fcntl.h>
# include <limits.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/wait.h>
# include <unistd.h>

extern int					g_exit_status;

// Token types
typedef enum s_type_token
{
	TOKEN_WORD,
	TOKEN_PIPE,
	TOKEN_REDI_IN,
	TOKEN_REDI_OUT,
	TOKEN_REDI_APPEND,
	TOKEN_REDI_HEREDOC
}							t_type_token;

// Token structure - node in linked list
typedef struct s_token
{
	t_type_token			type;
	char					*value;
	int						was_quoted;
	struct s_token			*next;
}							t_token;

// struct type dyal redirection
typedef enum e_redir_type
{
	REDIR_INPUT = 0,
	REDIR_OUTPUT,
	REDIR_APPEND,
	REDIR_HEREDOC
}							t_redir_type;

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
}							t_builtins_type;

// Structure jdida dial redirection
typedef struct s_redirection
{
	char					id;
	char					*filename;
	t_redir_type			type;
	int heredoc_quoted; // for heredoc
	struct s_redirection	*next;
}							t_redirection;

// struct deyal command
typedef struct s_command
{
	char					**args;
	int						is_builtin;
	int						has_heredoc;
	t_builtins_type			builtin_type;
	t_redirection *redirections; // linked list dial kol redirections
	struct s_command		*next;
}							t_command;

// struct deyal pipe
typedef struct s_pipeline
{
	t_command				*commands;
	int						cmd_count;
}							t_pipeline;

// struct dial environment
typedef struct s_env_manager
{
	char					**vars;
	int						count;
}							t_env_manager;

typedef struct s_heredoc
{
	int						count;
	int						max;
	char					**heredocs;
}							t_heredoc;

typedef struct s_parse_state
{
	int						i;
	int						start;
	int						seg_index;
	char					quote;
}							t_parse_state;

// main.c
int							withspace(char *line);

// lexer.c
t_token						*create_new_token(t_type_token type, char *value);
t_token						*lexer(const char *input, t_env_manager *mgr);
char						*handle_quotes(const char *input, int *i,
								int *error, t_env_manager *mgr);
t_token						*mixed_word(const char *input, int *i, int *error,
								t_env_manager *mgr);
void						skip_spaces(const char *input, int *i);
t_token						*get_next_token(const char *input, int *i,
								int *error, t_env_manager *mgr);

// utils
char						*ft_strjoin(char const *s1, char const *s2);
char						*ft_itoa(int n);
int							ft_isspace(int c);
int							ft_isalpha(int c);
char						*ft_substr(char const *s, unsigned int start,
								size_t len);
int							ft_strcmp(const char *s1, const char *s2);
char						*ft_strcat(char *dest, const char *src);
size_t						ft_strlen(const char *s);
ssize_t						ft_atoi(const char *str);
int							ft_strncmp(const char *s1, const char *s2,
								size_t n);
int							ft_isdigit(int c);
char						*ft_strchr(const char *s, int c);
char						*ft_strdup(const char *s1);
char						*ft_strcpy(char *dest, const char *src);
int							ft_isalnum(int c);
int							ft_strisspace(const char *str);
char						**ft_split(const char *s, char c);

// expand
char						*expand_variable(const char *input, int no_expand,
								t_env_manager *mgr);
char						*get_env(const char *name, t_env_manager *mgr);
char						*handle_dollar(const char *input, int *pos,
								t_env_manager *mgr);
int							get_var_name_len(const char *str);

// heredoc
void						parse_heredoc(t_token *tokens, t_command *cmd);

// bultins
t_builtins_type				builtins_type(char *cmd);
void						parse_builtins(t_command *cmd);

// command
t_command					*create_empty_cmd(void);
int							count_tokens(char **tokens);
int							copy_args(t_command *cmd, char **tokens);
int							count_just_args(char **tokens);
void						copy_args_skip_redir(t_command *cmd, char **tokens);
void						free_args(char **args, int count);

// redirection
bool						redirection(char *token);
void						handle_redirection(t_command *cmd, char **tokens);
void						free_redirections(t_redirection *redir);
t_redirection				*create_redirection(char *filename, int type);
void						add_redirection(t_command *cmd, char *filename,
								int type);

// pipeline
t_pipeline					*create_pipe(void);
void						add_cmd_to_pipe(t_pipeline *pipe, t_command *cmd);
char						**ft_split_pipes(char *input, int *pipe_count);
void						free_cmd(t_command *cmd);
void						free_pipeline(t_pipeline *pipe);
int							count_pipes(const char *input);
t_pipeline					*parse_pipe_complete(char *input,
								t_env_manager *mgr);
void						free_segments(char **segments, int count);

// main_parsing.c
char						**token_to_string_array(t_token *tokens);
t_command					*parse_complete_cmd(char *segment,
								t_env_manager *mgr);

// synatx error
int							is_operator(t_token *token);
int							is_redirection(t_token *token);
int							check_syntax_error(t_token *tokens);

// env_manager
t_env_manager				*create_env_manager(char **envp);
int							init_env_from_environ(t_env_manager *mgr,
								char **envp);
int							add_or_update_var(t_env_manager *mgr, char *var);
void						print_export_list(t_env_manager *mgr);
int							is_valid_identifier(const char *str);
void						bubble_sort(char **arr, int size);
int							export_with_value(char *arg, t_env_manager *mgr);
int							export_only_key(char *arg, t_env_manager *mgr);
// char						*get_env(const char *name);
char						*get_env(const char *name, t_env_manager *mgr);
int							add_var(t_env_manager *mgr, char *var);
char						*make_full_var(char *key, char *value);
int							append_var(t_env_manager *mgr, char *key,
								char *value);
char						*get_env_value(t_env_manager *mgr, const char *key);
int							update_var_if_exists(t_env_manager *mgr, char *var,
								size_t key_len);

// builtins_exec
int							builtin_cd(t_command *cmd, t_env_manager *mgr);
int							builtin_echo(t_command *cmd);
int							builtin_pwd(void);
int 						builtin_env(t_command *cmd, t_env_manager *mgr);
int							is_valid_numeric(const char *str);
int							check_exit_overflow(int sign,
								unsigned long long num, int digit);
int							convert_digits(const char *str, int sign,
								unsigned long long *num);
void						assign_value(int sign, unsigned long long num,
								long long *value);
int							convert_to_long_long(const char *str,
								long long *value);
int							builtin_exit(t_command *cmd);
int							builtin_export(t_command *cmd, t_env_manager *mgr);
int							builtin_unset(t_command *cmd, t_env_manager *mgr);
int							execute_builtin(t_command *cmd, t_env_manager *mgr);

// free
void						free_partial_vars(char **vars, int count);
void						free_env_manager(t_env_manager *mgr);
void						free_tokens(t_token *tokens);
void						free_2d_array(char **arr);
void						free_pipeline(t_pipeline *pipe);
void						free_cmd(t_command *cmd);
void						free_redirections(t_redirection *redirections);
void						free_split(char **arr);

// reduraction_exec
int							handle_output_stream_redirection(t_redirection *redir);
int							handle_input_stream_redirection(t_redirection *redir);
int							apply_redirection(t_redirection *redir);
int							execute_redirections(t_command *cmd);
void						report_redirection_error(const char *filename);

// single_cmd_exec
void						execute_child_process(t_command *cmd,
								t_env_manager *env_mgr);
int							handle_parent_wait(pid_t pid, int *status);
int							execute_external_command(t_command *cmd,
								t_env_manager *env_mgr);
int							execute_command(t_command *cmd,
								t_env_manager *env_mgr);
void						ft_putstr_fd(const char *s, int fd);
int							execute_builtin_with_redirections(t_command *cmd,
								t_env_manager *env_mgr);
int 						execute_redirections_only(t_command *cmd);

// get_path_exec
char						*join_path(char *dir, char *cmd);
char						*search_in_paths(char **paths, char *cmd);
char						*get_path(char *cmd, t_env_manager *mgr);

// heredoc_exec
void						cleanup_heredoc_files(int count);
int							count_total_heredocs(t_command *cmd);
int							handle_heredocs(t_command *cmd, t_env_manager *mgr);
int							count_total_heredocs(t_command *cmd);
int							process_heredoc_line(char *line, char *delimiter,
								char **content);
char						*read_heredoc_input(char *delimiter, t_env_manager *mgr);
int							write_heredoc_to_file(char *content, int id,
								char **filename);
int							process_single_heredoc(t_redirection *redir,
								t_heredoc *h, t_env_manager *mgr);

// pipeline_exec
int							execute_single_pipeline_command(t_command *cmd,
								t_env_manager *env_mgr, int *prev_fd_read,
								int *last_pid);
void						handle_parent_pipe_fds(int *prev_fd_read,
								int *current_pipe_fds, int is_last_command);
void						execute_piped_child_command(t_command *cmd,
								t_env_manager *env_mgr, int prev_fd_read,
								int *pipe_fds, int is_last_command);
int							handle_fork_error(int prev_fd_read, int *fd,
								int is_last_command);
int							handle_pipe_error(int prev_fd_read);
int							execute_pipeline(t_pipeline *pipeline,
								t_env_manager *env_mgr);
int							execute_single_pipeline_command(t_command *cmd,
								t_env_manager *env_mgr, int *prev_fd_read,
								int *last_pid);

// signals_exec
void						setup_parent_signals(void);
void						setup_child_signals(void);
void                        setup_heredoc_signals(void);

#endif