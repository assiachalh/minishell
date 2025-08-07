/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+        
	+:+     */
/*   By: aschalh <marvin@42.fr>                     +#+  +:+      
	+#+        */
/*                                                +#+#+#+#+#+  
	+#+           */
/*   Created: 2025/08/06 20:21:22 by aschalh           #+#    #+#             */
/*   Updated: 2025/08/06 20:21:24 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	redirection(char *token)
{
	return (ft_strcmp(token, "<") == 0 || ft_strcmp(token, ">") == 0
		|| ft_strcmp(token, ">>") == 0 || ft_strcmp(token, "<<") == 0);
}

void	process_redirection_token(t_command *cmd, char **tokens, int *i)
{
	if (ft_strcmp(tokens[*i], "<") == 0 && tokens[*i + 1])
	{
		add_redirection(cmd, tokens[*i + 1], REDIR_INPUT);
		*i += 2;
	}
	else if (ft_strcmp(tokens[*i], ">") == 0 && tokens[*i + 1])
	{
		add_redirection(cmd, tokens[*i + 1], REDIR_OUTPUT);
		*i += 2;
	}
	else if (ft_strcmp(tokens[*i], ">>") == 0 && tokens[*i + 1])
	{
		add_redirection(cmd, tokens[*i + 1], REDIR_APPEND);
		*i += 2;
	}
	else if (ft_strcmp(tokens[*i], "<<") == 0 && tokens[*i + 1])
	{
		add_redirection(cmd, tokens[*i + 1], REDIR_HEREDOC);
		*i += 2;
	}
	else
		(*i)++;
}

void	handle_redirection(t_command *cmd, char **tokens)
{
	int	i;

	i = 0;
	if (cmd->redirections)
	{
		free_redirections(cmd->redirections);
		cmd->redirections = NULL;
	}
	while (tokens[i])
		process_redirection_token(cmd, tokens, &i);
}

void	free_redirections(t_redirection *redir)
{
	t_redirection	*tmp;

	while (redir)
	{
		tmp = redir->next;
		free(redir->filename);
		free(redir);
		redir = tmp;
	}
}
