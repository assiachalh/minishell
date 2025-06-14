NAME = minishell
SRC = main.c \
builtin_cd.c \
builtin_echo.c \
builtin_pwd.c \
builtin_env.c \
builtin_exit.c \
builtin_export.c \
builtin_unset.c \
free.c \
libft_1.c \
libft_2.c \
libft_3.c \
handle_builtin.c \
environment.c \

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
