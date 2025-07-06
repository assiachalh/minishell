/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mixed_word_lexer.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+        
	+:+     */
/*   By: aschalh <marvin@42.fr>                     +#+  +:+      
	+#+        */
/*                                                +#+#+#+#+#+  
	+#+           */
/*   Created: 2025/06/12 20:22:02 by aschalh           #+#    #+#             */
/*   Updated: 2025/06/12 20:22:05 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char *handle_non_quoted_part(const char *input, int *i, int *error)
{
	int start = *i;
	int len;
	char *raw_part;
	char *expanded;

	while (input[*i] && !ft_strchr(" \t\n|<>\"\'", input[*i]))
		(*i)++;
	len = *i - start;
	raw_part = ft_substr(input, start, len);
	if (!raw_part)
		return (*error = 1, NULL);
	expanded = expand_variable(raw_part, 0);
	free(raw_part);
	return expanded;
}

char *get_next_part(const char *input, int *i, int *error)
{
	if (input[*i] == '"' || input[*i] == '\'')
		return handle_quotes(input, i, error);
	return handle_non_quoted_part(input, i, error);
}

t_token *mixed_word(const char *input, int *i, int *error)
{
	char *word = ft_strdup("");
	if (!word)
		return (*error = 1, NULL);

	while (input[*i] && !ft_strchr(" \t\n|<>", input[*i]))
	{
		char *part = get_next_part(input, i, error);
		char *tmp;

		if (!part || *error)
			return (free(word), NULL);
		tmp = ft_strjoin(word, part);
		free(word);
		free(part);
		if (!tmp)
			return (*error = 1, NULL);
		word = tmp;
	}
	return create_new_token(TOKEN_WORD, word);
}
// correct   walkin ba9i khasni n3awd n9ado 