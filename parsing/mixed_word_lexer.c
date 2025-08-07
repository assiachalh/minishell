/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mixed_word_lexer.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 20:18:49 by aschalh           #+#    #+#             */
/*   Updated: 2025/08/06 20:19:32 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*handle_non_quoted_part(const char *input, int *i, int *error,
		t_env_manager *mgr)
{
	int		start;
	int		len;
	char	*raw;
	char	*expanded;

	start = *i;
	while (input[*i] && !ft_strchr(" \t\n|<>\"\'", input[*i]))
		(*i)++;
	len = *i - start;
	raw = ft_substr(input, start, len);
	if (!raw)
	{
		*error = 1;
		return (NULL);
	}
	expanded = expand_variable(raw, 0, mgr);
	free(raw);
	return (expanded);
}

static char	*get_next_part(const char *input, int *i, int *error,
		t_env_manager *mgr)
{
	if (input[*i] == '"' || input[*i] == '\'')
		return (handle_quotes(input, i, error, mgr));
	return (handle_non_quoted_part(input, i, error, mgr));
}

t_token	*mixed_word(const char *input, int *i, int *error, t_env_manager *mgr)
{
	char	*word;
	char	*part;
	char	*tmp;

	word = ft_strdup("");
	if (!word)
		return (*error = 1, NULL);
	while (input[*i] && !ft_strchr(" \t\n|<>", input[*i]))
	{
		part = get_next_part(input, i, error, mgr);
		if (!part || *error)
			return (free(word), NULL);
		tmp = ft_strjoin(word, part);
		free(word);
		free(part);
		if (!tmp)
			return (*error = 1, NULL);
		word = tmp;
	}
	if (word[0] == '\0')
	{
		free(word);
		return (NULL);
	}
	return (create_new_token(TOKEN_WORD, word));
}
