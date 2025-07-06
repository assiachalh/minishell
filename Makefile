# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/12 20:23:29 by aschalh           #+#    #+#              #
#    Updated: 2025/06/13 11:23:31 by aschalh          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME    = minishell
CC      = cc
CFLAGS  = -Wall -Wextra -Werror -I. #-fsanitize=address
RM      = rm -f
SRCS = \
	main.c \
	print_token.c \
	print_args.c\
	parsing/lexer.c \
	parsing/handle_quotes.c \
	parsing/expander.c \
	parsing/handle_quotes_lexer.c\
	parsing/mixed_word_lexer.c\
	parsing/expand_dollar.c\
	parsing/heredoc.c\
	parsing/builtins.c\
	parsing/command.c\
	parsing/redirection.c\
	parsing/pipeline.c\
	parsing/syntax_error.c\
	parsing/main_parsing.c\
	utils/ft_isalnum.c \
	utils/ft_strdup.c \
	utils/ft_strjoin.c \
	utils/ft_substr.c \
	utils/ft_itoa.c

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
