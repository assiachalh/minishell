# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: narah <narah@student.42.fr>                +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/12 20:23:29 by aschalh           #+#    #+#              #
#    Updated: 2025/08/08 18:20:36 by narah            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME    = minishell
CC      = cc
CFLAGS  = -Wall -Wextra -Werror -I. -fsanitize=address
RM      = rm -f
SRCS = \
	main.c \
	parsing/lexer.c \
	parsing/expander.c \
	parsing/handle_quotes_lexer.c \
	parsing/mixed_word_lexer.c \
	parsing/expand_dollar.c \
	parsing/heredoc.c \
	parsing/builtins.c \
	parsing/command.c \
	parsing/command1.c \
	parsing/redirection.c \
	parsing/redirection1.c \
	parsing/pipeline.c \
	parsing/pipeline1.c \
	parsing/pipeline2.c \
	parsing/syntax_error.c \
	parsing/main_parsing.c \
	./get_next_line/get_next_line.c \
	utils/ft_itoa.c \
	utils/ft_split.c \
	utils/help1.c \
	utils/help2.c \
	utils/help3.c \
	free/free.c \
	execution/env_manager.c \
	execution/env_manager_2.c \
	execution/env_manager_3.c \
	execution/env_manager_4.c \
	execution/builtin_cd.c \
	execution/builtin_echo.c \
	execution/builtin_export.c \
	execution/builtin_pwd.c \
	execution/builtin_exit.c \
	execution/builtin_unset.c \
	execution/builtin_env.c \
	execution/builtin_exit_helpers.c \
	execution/builtin_exec.c \
	execution/reduraction.c \
	execution/single_cmd.c \
	execution/single_cmd_helpers.c \
	execution/get_path.c \
	execution/pipeline.c \
	execution/pipeline_helpers.c \
	execution/pipeline_helpers_2.c \
	execution/heredoc.c \
	execution/heredoc_helpers.c \
	#execution/signal.c \

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -lreadline -o $(NAME)

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
