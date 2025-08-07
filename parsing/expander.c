/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 20:13:43 by aschalh           #+#    #+#             */
/*   Updated: 2025/08/06 20:13:44 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_env(const char *name, t_env_manager *mgr)
{
	int		i;
	size_t	len;

	if (!name || !mgr || !mgr->vars)
		return (NULL);
	len = ft_strlen(name);
	i = 0;
	while (mgr->vars[i])
	{
		if (ft_strncmp(mgr->vars[i], name, len) == 0
			&& mgr->vars[i][len] == '=')
			return (mgr->vars[i] + len + 1);
		i++;
	}
	return (NULL);
}

int	get_var_name_len(const char *str)
{
	int	i;

	i = 0;
	while (str[i] && (ft_isalnum(str[i]) || str[i] == '_'))
		i++;
	return (i);
}

static char	*add_char_to_result(char *result, char c)
{
	char	*char_str;
	char	*new_result;

	char_str = malloc(2);
	if (!char_str)
		return (NULL);
	char_str[0] = c;
	char_str[1] = '\0';
	new_result = ft_strjoin(result, char_str);
	if (!new_result)
	{
		free(char_str);
		return (NULL);
	}
	free(result);
	free(char_str);
	return (new_result);
}

char	*expand_variable(const char *input, int no_expand, t_env_manager *mgr)
{
	char	*result;
	char	*temp;
	char	*expanded;
	int		i;

	if (!input)
		return (ft_strdup(""));
	if (no_expand)
		return (ft_strdup(input));
	result = ft_strdup("");
	i = 0;
	while (input[i])
	{
		if (input[i] == '$')
		{
			expanded = handle_dollar(input, &i, mgr);
			temp = ft_strjoin(result, expanded);
			free(result);
			free(expanded);
			result = temp;
		}
		else
			result = add_char_to_result(result, input[i++]);
	}
	return (result);
}
