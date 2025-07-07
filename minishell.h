#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <string.h>
# include <errno.h>
# include <limits.h>
# include <ctype.h>
#include <readline/history.h>
#include <readline/readline.h>
#include <fcntl.h>

extern int				g_exit_status;

// pipes
typedef struct s_pipe_info
{
	int prev_fd;
	int pipe_read;
	int pipe_write;
}	t_pipe_info;

// Token types
typedef enum s_type_token
{
	TOKEN_WORD,
	TOKEN_PIPE,
	TOKEN_REDI_IN,
	TOKEN_REDI_OUT,
	TOKEN_REDI_APPEND,
	TOKEN_REDI_HEREDOC
}						t_type_token;

// struct dial environment
typedef struct s_env_manager
{
    char **vars;
    int count;
} t_env_manager;

//structure type builtins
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
}t_builtins_type;

// Token structure - node in linked list
typedef struct s_token
{
	t_type_token		type;
	char				*value;
	int					was_quoted;
	struct s_token		*next;
}						t_token;

// struct deyal command
typedef struct s_command
{
	char				**args;
	char				**input_file;
	char				**output_file;
	int					append_mode;
	char				*heredoc_delim;
	int					is_builtin;
	int					has_heredoc;
	int					heredoc_quoted;
	t_builtins_type 	builtin_type;
	struct s_command	*next;
}						t_command;

// struct deyal pipe
typedef struct s_pipeline 
{
    t_command commands;   // head dyal linked list, liste dyal commandes
    int cmd_count;         // nombre dyal commandes
} t_pipeline;

//builtins_exec
int builtin_cd(char **args, t_env_manager *mgr);
int builtin_echo(char **args);
int builtin_pwd(void);
int builtin_env(t_env_manager *mgr);
int is_valid_numeric(const char *str);
int check_exit_overflow(int sign, unsigned long long num, int digit);
int convert_digits(const char *str, int sign, unsigned long long *num);
void assign_value(int sign, unsigned long long num, long long *value);
int convert_to_long_long(const char *str, long long *value);
int builtin_exit(char **args);
int builtin_export(char **args, t_env_manager *mgr);
int builtin_unset(char **args, t_env_manager *mgr);
void handle_builtin(char **args, t_env_manager *mgr);
//builtins_exec//env_manager
t_env_manager *create_env_manager(void);
void free_env_manager(t_env_manager *mgr);
int init_env_from_environ(t_env_manager *mgr, char **envp);
int add_or_update_var(t_env_manager *mgr, char *var);
void print_export_list(t_env_manager *mgr);
int is_valid_identifier(const char *str);
void bubble_sort(char **arr, int size);
int	export_with_value(char *arg, t_env_manager *mgr);
int	export_only_key(char *arg, t_env_manager *mgr);
void free_partial_vars(char **vars, int count);
char *get_env(const char *name);
int add_var(t_env_manager *mgr, char *var);
// main.c
int						withspace(char *line);
void					free_tokens(t_token *head);
// lexer.c
t_token					*create_new_token(t_type_token type, char *value);
t_token					*lexer(const char *input);
char					*handle_quotes(const char *input, int *i, int *error);
t_token					*mixed_word(const char *input, int *i, int *error);
void					skip_spaces(const char *input, int *i);
t_token					*get_next_token(const char *input, int *i, int *error);
char					*get_next_part(const char *input, int *i, int *error);
// utils
char					*ft_strjoin(char const *s1, char const *s2);
char					*ft_itoa(int n);
int						ft_isspace(int c);
int						ft_isalpha(int c);
char					*ft_substr(char const *s, unsigned int start,
							size_t len);
int ft_strcmp(const char *s1, const char *s2);
char *ft_strcat(char *dest, const char *src);
size_t	ft_strlen(const char *s);
ssize_t	ft_atoi(const char *str);
int	ft_strncmp(const char *s1, const char *s2, size_t n);
int	ft_isdigit(int c);
char	*ft_strchr(const char *s, int c);
char	*ft_strdup(const char *s1);
char *ft_strcpy(char *dest, const char *src);
int	ft_isalnum(int c);

// qoutes
char					*ft_quotes(char *value_token);
char					*remove_quotes(char *str);
char					*token_quotes(char *value_token);
// expand
char					*var_value(const char *str, int *var_len);
void					append_string(char *dest, int *j, const char *src);
void					expand_dollar(const char *input, int *i, char *result,
							int *j);
char					*expand_variable(char *str, int mode);
//heredoc
void parse_heredoc(t_token *tokens, t_command *cmd);

//bultins_par
t_builtins_type builtins_type(char *cmd);
void parse_builitins(t_command *cmd);

//command
t_command *create_empty_cmd(void);
int count_tokens(char **tokens);
void copy_args(t_command *cmd, char **tokens);
void free_commands (t_command *cmd);
void execute_command(t_command *cmd, t_env_manager *mgr);
char	*get_path(char *cmd);

// pipeline
t_pipeline *create_pipe(void);
void add_cmd_to_pipe(t_pipeline *pipe, t_command *cmd);
char **ft_split_pipes(char *input, int *pipe_count);
t_pipeline *parse_pipe_complete(char *input);
void free_cmd(t_command *cmd);
void free_pipeline(t_pipeline *pipe);


//redirection
int redirection(char *token);
void	handle_redirection(t_command *cmd, char **tokens);
int count_just_args(char **tokens);
void copy_args_skip_redir(t_command *cmd, char **tokens);

//pipeline_exec
void	handle_single_builtin(t_command *cmd, t_env_manager *mgr);
//int	create_pipe(t_command *cmd, int *pipefd);
void	fork_and_execute_command(t_command *cmd, t_env_manager *mgr, t_pipe_info pipe);
void	wait_all_children(void);
void	execute_pipeline(t_command *cmd_list, t_env_manager *mgr);

// redirections_exec
int	redirections(t_command *cmd);

// main_parsing.c
void free_token(t_token *tokens);
char **token_to_string_array(t_token *tokens);
t_command *parse_complete_cmd(char *sigment);

//synatx error
int is_operator(t_token *token);
int is_redirection(t_token *token);
int check_syntax_error(t_token *tokens);
 
// signals
void reset_child_signals(void);
void reset_child_signals(void);
void sigint_handler(void);
void setup_shell_signals(void);

#endif
