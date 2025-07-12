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

static t_env_manager *current_env_mgr = NULL; // new

t_env_manager *get_env_manager(void)
{
	return current_env_mgr;
}

void set_env_manager(t_env_manager *new_mgr)
{
	current_env_mgr = new_mgr;
}


char *get_env(const char *name)
{
	int		i;
	size_t	len;
	t_env_manager *mgr = get_env_manager();

	if (!name || !mgr || !mgr->vars)
		return (NULL);

	len = ft_strlen(name);
	i = 0;
	while (mgr->vars[i])
	{
		if (!ft_strncmp(mgr->vars[i], name, len) && mgr->vars[i][len] == '=')
			return (mgr->vars[i] + len + 1);
		i++;
	}
	return (NULL);
}

char *var_value(const char *str, int *var_len)
{
	int i = 0;
	char *name;
	char *value;
	char *result;

	while (str[i] && (ft_isalnum(str[i]) || str[i] == '_'))
		i++;
	*var_len = i;
	if (i == 0)
		return ft_strdup("");
	name = ft_substr(str, 0, i);
	if (!name)
		return NULL;
	value = get_env(name);
	if (value)
		result = ft_strdup(value);
	else
		result = ft_strdup("");

	free(name);
	return result;
}

int append_string_safe(char *dest, int *j, const char *src, int max_size)
{
	int i = 0;
	while (src[i] && *j < max_size - 1)
		dest[(*j)++] = src[i++];
	return (src[i] == '\0'); // 1 if completely copied
}

static void expand_loop(const char *str, char *result, int *j, int max_size)
{
	int i = 0;

	while (str[i])
	{
		if (str[i] == '$')
		{
			i++;
			expand_dollar(str, &i, result, j, max_size);
		}
		else if (*j < max_size - 1)
			result[(*j)++] = str[i++];
		else
			break;
	}
}

static int calculate_max_size(const char *str)
{
	int size = ft_strlen(str) * 2; // Plus reasonable estimate
	return (size + 128);		   // Small buffer for expansions
}

char *expand_variable(char *str, int no_expand)
{
	char *result;
	int max_size;
	int j = 0;

	if (no_expand || !str || str[0] == '\0')
	{
		if (!str)
			return (ft_strdup(""));
		return (ft_strdup(str));
	}
	max_size = calculate_max_size(str);
	result = malloc(max_size);
	if (!result)
		return NULL;

	expand_loop(str, result, &j, max_size);
	result[j] = '\0';
	return result;
}
// correct 4