/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command1.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 20:12:12 by aschalh           #+#    #+#             */
/*   Updated: 2025/08/06 20:12:15 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_just_args(char **tokens)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (tokens[i])
	{
		if (redirection(tokens[i]) && tokens[i + 1])
			i += 2;
		else
		{
			count++;
			i++;
		}
	}
	return (count);
}

static int	dup_and_store_arg(t_command *cmd, char *token, int j)
{
	cmd->args[j] = ft_strdup(token);
	if (!cmd->args[j])
	{
		free_args(cmd->args, j);
		cmd->args = NULL;
		return (0);
	}
	return (1);
}

void	copy_args_skip_redir(t_command *cmd, char **tokens)
{
	int	count;
	int	i;
	int	j;

	count = count_just_args(tokens);
	i = 0;
	j = 0;
	cmd->args = malloc(sizeof(char *) * (count + 1));
	if (!cmd->args)
		return ;
	while (tokens[i])
	{
		if (redirection(tokens[i]) && tokens[i + 1])
			i += 2;
		else
		{
			if (!dup_and_store_arg(cmd, tokens[i], j))
				return ;
			j++;
			i++;
		}
	}
	cmd->args[j] = NULL;
}
