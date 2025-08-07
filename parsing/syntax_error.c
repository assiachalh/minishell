/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_error.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 20:21:31 by aschalh           #+#    #+#             */
/*   Updated: 2025/08/06 20:21:34 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_operator(t_token *token)
{
	if (!token)
		return (0);
	return (token->type == TOKEN_PIPE || token->type == TOKEN_REDI_IN
		|| token->type == TOKEN_REDI_OUT || token->type == TOKEN_REDI_APPEND
		|| token->type == TOKEN_REDI_HEREDOC);
}

int	is_redirection(t_token *token)
{
	if (!token)
		return (0);
	return (token->type == TOKEN_REDI_IN || token->type == TOKEN_REDI_OUT
		|| token->type == TOKEN_REDI_APPEND
		|| token->type == TOKEN_REDI_HEREDOC);
}

int	check_syntax_error(t_token *tokens)
{
	t_token	*curr;
	t_token	*next;

	curr = tokens;
	if (!curr)
		return (0);
	if (curr->type == TOKEN_PIPE)
		return (1);
	while (curr)
	{
		next = curr->next;
		if (curr->type == TOKEN_PIPE && (!next || next->type == TOKEN_PIPE))
			return (1);
		if (is_redirection(curr) && (!next || next->type != TOKEN_WORD))
			return (1);
		if (is_redirection(curr) && is_operator(next))
			return (1);
		if (is_operator(curr) && !next)
			return (1);
		curr = curr->next;
	}
	return (0);
}
