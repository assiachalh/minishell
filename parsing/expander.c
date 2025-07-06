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
		return NULL;
	value = getenv(name);
	if (!value)
		return ft_strdup(""); // Return empty string if not found
	return ft_strdup(value);  // ft_strdup to malloc new string
}

char *var_value(const char *str, int *var_len)
{
	int i = 0;
	char *name;
	char *value;

	while (str[i] && (ft_isalnum(str[i]) || str[i] == '_'))
		i++;

	*var_len = i;
	if (i == 0)
		return ft_strdup("");

	name = ft_substr(str, 0, i);
	if (!name)
		return NULL;

	value = get_env(name); // Already malloced
	free(name);
	return value;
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
// good ila we9a3 mochkil f export n3arfo mn global variable