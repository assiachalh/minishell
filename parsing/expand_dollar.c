/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_dollar.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 20:12:56 by aschalh           #+#    #+#             */
/*   Updated: 2025/08/06 20:13:12 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*handle_env_variable(const char *input, int *pos,
		t_env_manager *mgr)
{
	char	*var_name;
	char	*value;
	int		len;

	len = get_var_name_len(&input[*pos]);
	var_name = ft_substr(input, *pos, len);
	*pos += len;
	value = get_env(var_name, mgr);
	free(var_name);
	if (value)
		return (ft_strdup(value));
	return (ft_strdup(""));
}

char	*handle_dollar(const char *input, int *pos, t_env_manager *mgr)
{
	(*pos)++;
	if (!input[*pos])
		return (ft_strdup("$"));
	if (input[*pos] == '?')
	{
		(*pos)++;
		return (ft_itoa(g_exit_status));
	}
	if (input[*pos] == '0')
	{
		(*pos)++;
		return (ft_strdup("minishell"));
	}
	if (ft_isalpha(input[*pos]) || input[*pos] == '_')
		return (handle_env_variable(input, pos, mgr));
	return (ft_strdup("$"));
}
