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

static void	expand_special_var(const char *input, int *i, char *result, int *j)
{
	char	*str;

	if (input[*i] == '?')
	{
		str = ft_itoa(g_exit_status);
		append_string(result, j, str);
		free(str);
		(*i)++;
	}
	else if (input[*i] == '$')
	{
		str = ft_itoa(getpid());
		append_string(result, j, str);
		free(str);
		(*i)++;
	}
}

void	expand_dollar(const char *input, int *i, char *result, int *j)
{
	char	*value;
	int		var_len;

	if (input[*i] == '\0')
	{
		result[(*j)++] = '$';
		return ;
	}
	if (input[*i] == '?' || input[*i] == '$')
		expand_special_var(input, i, result, j);
	else if (ft_isalpha(input[*i]) || input[*i] == '_')
	{
		value = var_value(&input[*i], &var_len);
		append_string(result, j, value);
		free(value);
		*i += var_len;
	}
	else
	{
		result[(*j)++] = '$';
		result[(*j)++] = input[(*i)++];
	}
}
