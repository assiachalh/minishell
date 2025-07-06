#include "minishell.h"

void parse_heredoc(t_token *tokens, t_command *cmd)
{
    if (!tokens || !cmd)
        return;
    while (tokens)   
    {
        if (tokens->type == TOKEN_REDI_HEREDOC && tokens->next 
            && tokens->next->type == TOKEN_WORD)
        {
            cmd->has_heredoc = 1;
            // Free l'qadim 9bal ma t'allocate jdid
            if (cmd->heredoc_delim)
                free(cmd->heredoc_delim);
            cmd->heredoc_delim = ft_strdup(tokens->next->value);
            cmd->heredoc_quoted = tokens->next->was_quoted;
        }
        tokens = tokens->next;
    }
}
// heredoc  li kan andi kan kaychouf akhir heredoc wdaba kaychouf bezaf che7al makano
//correct