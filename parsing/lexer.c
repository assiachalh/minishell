/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 20:21:36 by aschalh           #+#    #+#             */
/*   Updated: 2025/06/13 13:13:12 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token *create_new_token(t_type_token type, char *value)
{
	t_token *new_token;

	new_token = malloc(sizeof(t_token));
	if (!new_token)
	{
		free(value);
		return (NULL);
	}
	new_token->type = type;
	new_token->value = value;
	new_token->next = NULL;
	return (new_token);
}

void skip_spaces(const char *input, int *i)
{
	while (input[*i] && ft_isspace(input[*i]))
		(*i)++;
}

t_token *get_next_token(const char *input, int *i, int *error)
{
	t_token *token = NULL;

	if (input[*i] == '<' && input[*i + 1] == '<')
		return (*i += 2, create_new_token(TOKEN_REDI_HEREDOC, ft_strdup("<<")));
	else if (input[*i] == '>' && input[*i + 1] == '>')
		return (*i += 2, create_new_token(TOKEN_REDI_APPEND, ft_strdup(">>")));
	else if (input[*i] == '|')
		return ((*i)++, create_new_token(TOKEN_PIPE, ft_strdup("|")));
	else if (input[*i] == '<')
		return ((*i)++, create_new_token(TOKEN_REDI_IN, ft_strdup("<")));
	else if (input[*i] == '>')
		return ((*i)++, create_new_token(TOKEN_REDI_OUT, ft_strdup(">")));
	else
		token = mixed_word(input, i, error);
	if (!token || !token->value)
	{
		*error = 1;
		if (token)
			free(token);
		return NULL;
	}
	return token;
}

static t_token *process_tokens(const char *input, int *i, int *error)
{
	t_token *head = NULL;
	t_token *tail = NULL;
	t_token *new_token;

	while (input[*i])
	{
		skip_spaces(input, i);
		if (!input[*i])
			break;
		new_token = get_next_token(input, i, error);
		if (!new_token || *error)
		{
			free_tokens(head);
			return (NULL);
		}
		if (!head)
			head = new_token;
		else
			tail->next = new_token;
		tail = new_token;
	}
	return head;
}

t_token *lexer(const char *input)
{
	int i;
	int error;

	i = 0;
	error = 0;
	return process_tokens(input, &i, &error);
}
// correct   walkin  khasni n3awd  nchoufo 