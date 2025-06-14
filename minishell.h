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


typedef enum s_type_token 
{
    TOKEN_WORD,         // word like "echo", "hello", "file.txt"
    TOKEN_PIPE,         // | pipe
    TOKEN_REDI_IN,      // < input
    TOKEN_REDI_OUT,     // > output
    TOKEN_REDI_APPEND,  // >> append to file
    TOKEN_REDI_HERDOC,  // << heredoc
    TOKEN_AND,          // && logical and
    TOKEN_OR,           // || logical or
    TOKEN_SEMICOLON     // ; semicolon
} t_type_token;

// struct dial environment
typedef struct s_env_manager
{
    char **vars;
    int count;
} t_env_manager;

// Token structure - node in linked list
typedef struct s_token 
{
    t_type_token type;      // type of token from enum
    char value;            // string content: "ls", "|", "<"
    struct s_token *next;   // pointer to next token -> linked list
} t_token;

//struct deyal command 
typedef struct s_command 
{
    char *args;           // arguments dyal commande
    char input_file;      // fichier dyal entree (<)
    char output_file;     // fichier dyal sortie (>)
    int append_mode;       // mode append (>>) -> ila kan >> = 1 , > = 0
    char heredoc_delim;   // delimiteur heredoc (<<)
    struct s_command *next;
} t_command;
// struct deyal pipe
typedef struct s_pipeline 
{
    t_command commands;   // head dyal linked list, liste dyal commandes
    int cmd_count;         // nombre dyal commandes
} t_pipeline;

void builtin_cd(char **args, t_env_manager *mgr);
void builtin_echo(char **args);
void builtin_pwd(void);
void builtin_env(t_env_manager *mgr);
void builtin_exit(char **args);
void handle_builtin(char **args, t_env_manager *mgr);
void free_split(char **split);
int ft_strcmp(const char *s1, const char *s2);
char *ft_strcat(char *dest, const char *src);
size_t	ft_strlen(const char *s);
char	**ft_split(const char *s, char c);
ssize_t	ft_atoi(const char *str);
void	*ft_memset(void *b, int c, size_t len);
void	*ft_calloc(size_t count, size_t size);
int	ft_strncmp(const char *s1, const char *s2, size_t n);
int	ft_isdigit(int c);
char	*ft_strchr(const char *s, int c);
char	*ft_strdup(const char *s1);
t_env_manager *create_env_manager(void);
void free_env_manager(t_env_manager *mgr);
int init_env_from_environ(t_env_manager *mgr, char **envp);
int add_or_update_var(t_env_manager *mgr, char *var);
int builtin_export(char **args, t_env_manager *mgr);
int builtin_unset(char **args, t_env_manager *mgr);
void print_export_list(t_env_manager *mgr);
int is_valid_identifier(const char *str);
void bubble_sort(char **arr, int size);
int	export_with_value(char *arg, t_env_manager *mgr);
int	export_only_key(char *arg, t_env_manager *mgr);
char *ft_strcpy(char *dest, const char *src);
void free_partial_vars(char **vars, int count);
int add_var(t_env_manager *mgr, char *var);


#endif
