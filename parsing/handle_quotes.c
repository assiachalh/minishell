/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_quotes.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 22:11:46 by aschalh           #+#    #+#             */
/*   Updated: 2025/06/12 22:11:50 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*remove_quotes(char *str)
{
	int	len;

	len = ft_strlen(str);
	if (len < 2)
		return (ft_strdup(str));
	return (ft_substr(str, 1, len - 2));
}

char	*token_quotes(char *value_token)
{
	char	*unquoted;
	char	*expanded;

	if (value_token[0] == '\''
		&& value_token[ft_strlen(value_token) - 1] == '\'')
		return (remove_quotes(value_token));
	if (value_token[0] == '"' && value_token[ft_strlen(value_token) - 1] == '"')
	{
		unquoted = remove_quotes(value_token);
		expanded = expand_variable(unquoted, 0);
		free(unquoted);
		return (expanded);
	}
	return (expand_variable(value_token, 0));
}

char	*ft_quotes(char *value_token)
{
	char	*result;
	char	*tmp;
	int		len;

	result = NULL;
	tmp = NULL;
	len = ft_strlen(value_token);
	if (len >= 2 && value_token[0] == '\'' && value_token[len - 1] == '\'')
		result = remove_quotes(value_token);
	else if (len >= 2 && value_token[0] == '"' && value_token[len - 1] == '"')
	{
		tmp = remove_quotes(value_token);
		result = expand_variable(tmp, 0);
		free(tmp);
	}
	else
		result = expand_variable(value_token, 0);
	return (result);
}
