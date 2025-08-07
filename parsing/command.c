/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 20:12:26 by aschalh           #+#    #+#             */
/*   Updated: 2025/08/06 20:12:28 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_command	*create_empty_cmd(void)
{
	t_command	*cmd;

	cmd = malloc(sizeof(t_command));
	if (!cmd)
		return (NULL);
	cmd->args = NULL;
	cmd->redirections = NULL;
	cmd->is_builtin = 0;
	cmd->has_heredoc = 0;
	cmd->builtin_type = NOT_BUILTIN;
	cmd->next = NULL;
	return (cmd);
}

int	count_tokens(char **tokens)
{
	int	count;

	count = 0;
	while (tokens[count])
		count++;
	return (count);
}

void	free_args(char **args, int count)
{
	while (--count >= 0)
		free(args[count]);
	free(args);
}

int	copy_args(t_command *cmd, char **tokens)
{
	int	i;
	int	count;

	i = 0;
	count = count_tokens(tokens);
	cmd->args = malloc(sizeof(char *) * (count + 1));
	if (!cmd->args)
		return (0);
	while (i < count)
	{
		cmd->args[i] = ft_strdup(tokens[i]);
		if (!cmd->args[i])
		{
			free_args(cmd->args, i);
			cmd->args = NULL;
			return (0);
		}
		i++;
	}
	cmd->args[count] = NULL;
	return (1);
}
