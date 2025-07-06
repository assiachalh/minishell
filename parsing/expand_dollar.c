/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_dollar.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 20:20:32 by aschalh           #+#    #+#             */
/*   Updated: 2025/06/12 20:20:36 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void expand_special_var(const char *input, int *i, char *result, int *j, int max_size)
{
	char *status_str;

	if (input[*i] == '?')
	{
		status_str = ft_itoa(g_exit_status);
		if (status_str)
		{
			append_string_safe(result, j, status_str, max_size);
			free(status_str);
		}
		(*i)++;
	}
}

void expand_dollar(const char *input, int *i, char *result, int *j, int max_size)
{
	char *value;
	int var_len;

	if (input[*i] == '\0')
	{
		if (*j < max_size - 1)
			result[(*j)++] = '$';
		return;
	}
	if (input[*i] == '?')
		expand_special_var(input, i, result, j, max_size);
	else if (ft_isalpha(input[*i]) || input[*i] == '_')
	{
		value = var_value(&input[*i], &var_len);
		if (value)
		{
			append_string_safe(result, j, value, max_size);
			free(value);
		}
		(*i) += var_len;
	}
	else
	{
		if (*j < max_size - 1)
			result[(*j)++] = '$';
		if (*j < max_size - 1)
			result[(*j)++] = input[(*i)++];
	}
}
// good ila we9a3 mochkil f export n3arfo mn global variable