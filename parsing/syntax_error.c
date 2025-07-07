#include "minishell.h"

int is_operator(t_token *token)
{
	if (!token)
		return (0);
	return (token->type == TOKEN_PIPE
		|| token->type == TOKEN_REDI_IN
		|| token->type == TOKEN_REDI_OUT
		|| token->type == TOKEN_REDI_APPEND
		|| token->type == TOKEN_REDI_HEREDOC);
}

int is_redirection(t_token *token)
{
	if (!token)
		return (0);
	return (token->type == TOKEN_REDI_IN
		|| token->type == TOKEN_REDI_OUT
		|| token->type == TOKEN_REDI_APPEND
		|| token->type == TOKEN_REDI_HEREDOC);
}

int check_syntax_error(t_token *tokens)
{
	t_token *curr = tokens;
	t_token *next;

	if (!curr)
		return (0);
	if (curr->type == TOKEN_PIPE) // pipe flawl
		return (1);
	while (curr)
	{
		next = curr->next;
		if (curr->type == TOKEN_PIPE && (!next || next->type == TOKEN_PIPE)) // double pipe or pipe f end
			return (1);
		if (is_redirection(curr) && (!next || next->type != TOKEN_WORD)) // redi without word
			return (1);
		if (is_redirection(curr) && is_operator(next)) // redi after operator
			return (1);
		if (is_operator(curr) && !next) // opretor f end
			return (1);
		if ((curr->type == TOKEN_PIPE && is_redirection(next)) // mix pipe redi
			|| (is_redirection(curr) && next && next->type == TOKEN_PIPE))
			return (1);
		curr = curr->next;
	}
	return (0);
}

