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
    t_token *curr;

    curr = tokens;
    if (!curr)
        return (0);
    //  Error: line starts with pipe   ->  |ls
    if (curr->type == TOKEN_PIPE)
        return (write(2, "syntax error near unexpected token `|'\n", 39), 1);
    while (curr)
    {
        //  Error: double pipe -> ||
        if (curr->type == TOKEN_PIPE && (!curr->next || curr->next->type == TOKEN_PIPE))
            return (write(2, "syntax error near unexpected token `|'\n", 39), 1);

        //  Error: redirection without target   -> ls > 
        if (is_redirection(curr) && (!curr->next || curr->next->type != TOKEN_WORD))
        {
            if (!curr->next)
                write(2, "syntax error: unexpected end of input\n", 39);
            else
                write(2, "syntax error near unexpected token\n", 36);
            return (1);
        }
        //  redirection directly before/after a pipe -> ls > | wc or ls  | > wc
        if (is_redirection(curr) && curr->next && curr->next->type == TOKEN_PIPE)
            return (write(2, "syntax error near unexpected token `|'\n", 39), 1);
        if (curr->type == TOKEN_PIPE && curr->next && is_redirection(curr->next))
            return (write(2, "syntax error near unexpected token after `|'\n", 45), 1);
        //  operator at end of input -> echo hello |  or cat file > 
        if (is_operator(curr) && curr->next == NULL)
        {
            write(2, "syntax error: unexpected end of input\n", 39);
            return (1);
        }
        //  2 redirections directly after each other   ->   echo hi > < file    or cat << > file
        if (is_redirection(curr) && is_operator(curr->next))
        {
            write(2, "syntax error near unexpected token\n", 36);
            return (1);
        }
        curr = curr->next;
    }
    return (0);
}
