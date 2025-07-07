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

static int find_end_quote(const char *input, int *i, char quote, int *error)
{
	int len = 0;
	while (input[*i] && input[*i] != quote)
	{
		(*i)++;
		len++;
	}
	if (!input[*i])
	{
		*error = 1;
		write(2, "error : unclosed quote\n", 24);
		return -1;
	}
	return len;
}

static char *extract_quoted_string(const char *input, int start, int len)
{
	if (len <= 0)
		return ft_strdup("");
	return ft_substr(input, start, len);
}

char *handle_quotes(const char *input, int *i, int *error)
{
	char quote = input[*i];
	int start = ++(*i);
	char *raw;
	int len = find_end_quote(input, i, quote, error);
	 if (!input || !i || !error)
        return NULL;
	if (len == -1)
		return NULL;
	quote = input[*i];
    if (quote != '"' && quote != '\'')
	{
        return NULL;
	} 
	raw = extract_quoted_string(input, start, len);
	if (!raw)
	{
		return NULL;
	}
	(*i)++; // skip closing quote
	char *expanded = expand_variable(raw, quote == '\'');
	free(raw);
	return expanded;
}
// correct    ba9i khassni n3awd n9ad fih