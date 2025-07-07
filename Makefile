NAME = minishell
SRC = main.c \
builtins_exec/builtin_cd.c \
builtins_exec/builtin_echo.c \
builtins_exec/builtin_pwd.c \
builtins_exec/builtin_env.c \
builtins_exec/builtin_exit.c \
builtins_exec/builtin_export.c \
builtins_exec/builtin_unset.c \
builtins_exec/free.c \
builtins_exec/handle_builtin.c \
builtins_exec/env_manager.c \
builtins_exec/env_manager_2.c \
builtins_exec/env_manager_3.c \
builtins_exec/builtin_exit_helpers.c \
parsing/lexer.c \
parsing/handle_quotes.c \
parsing/expander.c \
parsing/handle_quotes_lexer.c \
parsing/mixed_word_lexer.c \
parsing/expand_dollar.c \
parsing/heredoc.c \
parsing/builtins.c \
parsing/command.c \
parsing/main_parsing.c \
utils/ft_strjoin.c \
utils/ft_substr.c \
utils/ft_itoa.c \
utils/ft_isalnum.c \
utils/ft_isalpha.c \
utils/ft_atoi.c \
utils/ft_isdigit.c \
utils/ft_strcat.c \
utils/ft_strchr.c \
utils/ft_strcmp.c \
utils/ft_strcpy.c \
utils/ft_strdup.c \
utils/ft_strlen.c \
utils/ft_strncmp.c \
utils/ft_isspace.c \
execution/execute.c \
execution/pipeline_helpers.c \
execution/pipeline.c \
execution/redirections.c \
execution/heredoc_helpers.c \
execution/heredoc.c \
execution/signals \


OBJ = $(SRC:.c=.o)
CC = cc
CFLAGS = -Wall -Wextra -Werror -I.

all: $(NAME)
$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -lreadline -o $(NAME) $(OBJ)

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re: fclean all
