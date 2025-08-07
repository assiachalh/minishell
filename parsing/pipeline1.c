/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline1.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 20:20:10 by aschalh           #+#    #+#             */
/*   Updated: 2025/08/06 20:20:14 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_pipeline	*create_pipe(void)
{
	t_pipeline	*pipe;

	pipe = malloc(sizeof(t_pipeline));
	if (!pipe)
		return (NULL);
	pipe->commands = NULL;
	pipe->cmd_count = 0;
	return (pipe);
}

void	free_cmd(t_command *cmd)
{
	int	i;

	if (!cmd)
		return ;
	if (cmd->args)
	{
		i = 0;
		while (cmd->args[i])
		{
			free(cmd->args[i]);
			i++;
		}
		free(cmd->args);
	}
	free_redirections(cmd->redirections);
	free(cmd);
}

void	free_pipeline(t_pipeline *pipe)
{
	t_command	*tmp;
	t_command	*next;

	if (!pipe)
		return ;
	tmp = pipe->commands;
	while (tmp)
	{
		next = tmp->next;
		free_cmd(tmp);
		tmp = next;
	}
	free(pipe);
}

void	add_cmd_to_pipe(t_pipeline *pipe, t_command *cmd)
{
	t_command	*current;

	if (!pipe || !cmd)
		return ;
	if (!pipe->commands)
		pipe->commands = cmd;
	else
	{
		current = pipe->commands;
		while (current->next)
			current = current->next;
		current->next = cmd;
	}
	pipe->cmd_count++;
}

int	count_pipes(const char *input)
{
	int		count;
	int		i;
	char	quote;

	count = 1;
	i = 0;
	quote = 0;
	while (input[i])
	{
		if (!quote && (input[i] == '"' || input[i] == '\''))
			quote = input[i];
		else if (quote && input[i] == quote)
			quote = 0;
		else if (!quote && input[i] == '|')
			count++;
		i++;
	}
	return (count);
}
