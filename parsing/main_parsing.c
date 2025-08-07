/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_parsing.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 20:16:39 by aschalh           #+#    #+#             */
/*   Updated: 2025/08/06 20:17:23 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_2d_array(char **arr)
{
	int	i;

	i = 0;
	if (!arr)
		return ;
	while (arr[i])
		free(arr[i++]);
	free(arr);
}

static char	**allocate_init_result(t_token *tokens, int count)
{
	char	**result;
	t_token	*tmp;
	int		i;

	result = malloc(sizeof(char *) * (count + 1));
	if (!result)
		return (NULL);
	tmp = tokens;
	i = 0;
	while (i < count)
	{
		result[i] = ft_strdup(tmp->value);
		if (!result[i])
		{
			while (--i >= 0)
				free(result[i]);
			free(result);
			return (NULL);
		}
		tmp = tmp->next;
		i++;
	}
	result[i] = NULL;
	return (result);
}

char	**token_to_string_array(t_token *tokens)
{
	int		count;
	t_token	*tmp;

	count = 0;
	tmp = tokens;
	while (tmp)
	{
		count++;
		tmp = tmp->next;
	}
	return (allocate_init_result(tokens, count));
}

t_command	*parse_complete_cmd(char *segment, t_env_manager *mgr)
{
	t_command	*cmd;
	t_token		*tokens;
	char		**string_tokens;

	cmd = create_empty_cmd();
	if (!cmd)
		return (NULL);
	tokens = lexer(segment, mgr);
	if (!tokens)
		return (free(cmd), NULL);
	string_tokens = token_to_string_array(tokens);
	if (!string_tokens)
	{
		free_tokens(tokens);
		free(cmd);
		return (NULL);
	}
	handle_redirection(cmd, string_tokens);
	copy_args_skip_redir(cmd, string_tokens);
	parse_builtins(cmd);
	free_2d_array(string_tokens);
	free_tokens(tokens);
	return (cmd);
}
