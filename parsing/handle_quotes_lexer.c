/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_quotes_lexer.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 20:14:11 by aschalh           #+#    #+#             */
/*   Updated: 2025/08/06 20:14:45 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	find_end_quote(const char *input, int *i, char quote, int *error)
{
	int	len;

	len = 0;
	while (input[*i] && input[*i] != quote)
	{
		(*i)++;
		len++;
	}
	if (!input[*i])
	{
		*error = 1;
		write(2, "error : unclosed quote\n", 24);
		return (-1);
	}
	return (len);
}

static char	*extract_quoted_string(const char *input, int start, int len)
{
	if (len <= 0)
		return (ft_strdup(""));
	return (ft_substr(input, start, len));
}

char	*handle_quotes(const char *input, int *i, int *error,
		t_env_manager *mgr)
{
	char	quote;
	int		start;
	char	*raw;
	int		len;
	char	*expanded;

	quote = input[*i];
	start = ++(*i);
	len = find_end_quote(input, i, quote, error);
	if (!input || !i || !error)
		return (NULL);
	if (len == -1)
		return (NULL);
	quote = input[*i];
	if (quote != '"' && quote != '\'')
		return (NULL);
	raw = extract_quoted_string(input, start, len);
	if (!raw)
		return (NULL);
	(*i)++;
	expanded = expand_variable(raw, quote == '\'', mgr);
	free(raw);
	return (expanded);
}
