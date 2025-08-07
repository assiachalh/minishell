/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 20:15:24 by aschalh           #+#    #+#             */
/*   Updated: 2025/08/06 20:15:26 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_redirection	*create_heredoc(char *delimiter, int quoted)
{
	t_redirection	*redir;

	redir = malloc(sizeof(t_redirection));
	if (!redir)
		return (NULL);
	redir->filename = ft_strdup(delimiter);
	if (!redir->filename)
	{
		free(redir);
		return (NULL);
	}
	redir->type = REDIR_HEREDOC;
	redir->heredoc_quoted = quoted;
	redir->next = NULL;
	return (redir);
}

void	add_heredoc(t_command *cmd, char *delimiter, int quoted)
{
	t_redirection	*new_redir;
	t_redirection	*current;

	new_redir = create_heredoc(delimiter, quoted);
	if (!new_redir)
		return ;
	if (!cmd->redirections)
		cmd->redirections = new_redir;
	else
	{
		current = cmd->redirections;
		while (current->next)
			current = current->next;
		current->next = new_redir;
	}
}

void	parse_heredoc(t_token *tokens, t_command *cmd)
{
	while (tokens)
	{
		if (tokens->type == TOKEN_REDI_HEREDOC && tokens->next
			&& tokens->next->type == TOKEN_WORD)
		{
			add_heredoc(cmd, tokens->next->value, tokens->next->was_quoted);
			cmd->has_heredoc = 1;
		}
		tokens = tokens->next;
	}
}
