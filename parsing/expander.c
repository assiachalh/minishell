/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 20:20:53 by aschalh           #+#    #+#             */
/*   Updated: 2025/06/13 13:49:47 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char *get_env(const char *name)
{
    char *value;

    if (!name || *name == '\0' || ft_strchr(name, '='))
        return (NULL);
    value = getenv(name);
    if (!value)
        return (NULL);
    return (ft_strdup(value));
}

char	*var_value(const char *str, int *var_len)
{
	int		i;
	char	*name;
	char	*value;
	char	*result;

	i = 0;
	while (str[i] && (ft_isalnum(str[i]) || str[i] == '_'))
		i++;
	*var_len = i;
	if (i == 0)
		return (ft_strdup(""));
	name = ft_substr(str, 0, i);
	value = get_env(name);
	if (value)
		result = value;
	else
		result = ft_strdup("");
	free(name);
	return (result);
}

void	append_string(char *dest, int *j, const char *src)
{
	int	i;

	i = 0;
	while (src[i])
	{
		dest[(*j)++] = src[i];
		i++;
	}
}

static void	expand_loop(const char *str, char *result, int *j)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '$')
		{
			i++;
			expand_dollar(str, &i, result, j);
		}
		else
			result[(*j)++] = str[i++];
	}
}

char	*expand_variable(char *str, int no_expand)
{
	char	*result;
	int		j;
	int		str_len;
	
	if (no_expand || !str || str[0] == '\0')
	{
		if (!str)
			return (ft_strdup(""));
		return (ft_strdup(str));
	}
	str_len = ft_strlen(str);
	result = malloc(str_len * 50 + 1000); // check after?
	if (!result)
		return (NULL);
	j = 0;
	expand_loop(str, result, &j);
	result[j] = '\0';
	result = realloc(result, j + 1);
	if (!result)
		return (NULL);
	return (result);
}
