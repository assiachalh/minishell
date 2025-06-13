/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_quotes_lexer.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+
	+:+     */
/*   By: aschalh <marvin@42.fr>                     +#+  +:+
	+#+        */
/*                                                +#+#+#+#+#+
	+#+           */
/*   Created: 2025/06/12 20:21:14 by aschalh           #+#    #+#             */
/*   Updated: 2025/06/12 20:21:16 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	find_end_quote(const char *input, int *i, char quote, int *error)
{
	int	len;

	len = 0;
	while (input[*i] && input[*i] != quote)
	{
		if (input[*i] == '\\' && input[*i + 1] == quote)
		{
			(*i) += 2;
			len += 2;
		}
		else
		{
			(*i)++;
			len++;
		}
	}
	if (!input[*i])
	{
		*error = 1;
		printf("error : unclosed quote\n");
		return (-1);
	}
	return (len);
}

static char	*extract_quoted_string(const char *input, int start, int len)
{
	char	*raw;

	if (len == 0)
		return (ft_strdup(""));
	raw = ft_substr(input, start, len);
	return (raw);
}

char	*handle_quotes(const char *input, int *i, int *error)
{
	char	quote;
	int		start;
	int		len;
	char	*raw;
	char	*expand;

	quote = input[*i];
	start = ++(*i);
	len = find_end_quote(input, i, quote, error);
	if (len == -1)
		return (NULL);
	(*i)++;
	raw = extract_quoted_string(input, start, len);
	if (!raw)
		return (NULL);
	expand = expand_variable(raw, quote == '\'');
	free(raw);
	return (expand);
}
