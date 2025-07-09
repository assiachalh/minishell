#include "minishell.h"

t_redirection *create_redirection(char *filename, int type)
{
    t_redirection *redir = malloc(sizeof(t_redirection));
    if (!redir)
        return NULL;
    redir->filename = ft_strdup(filename);
    if (!redir->filename)
    {
        free(redir);
        return NULL;
    }
    redir->type = type;
    redir->heredoc_quoted = 0;
    redir->next = NULL;
    return redir;
}

void add_redirection(t_command *cmd, char *filename, int type)
{
    t_redirection *new_redir = create_redirection(filename, type);
    if (!new_redir)
        return;
    if (!cmd->redirections)
        cmd->redirections = new_redir;
    else
    {
        t_redirection *current = cmd->redirections;
        while (current->next)
            current = current->next;
        current->next = new_redir;
    }
}

bool redirection(char *token)
{
    return (
        ft_strcmp(token, "<") == 0 ||
        ft_strcmp(token, ">") == 0 ||
        ft_strcmp(token, ">>") == 0 ||
        ft_strcmp(token, "<<") == 0);
}

void process_redirection_token(t_command *cmd, char **tokens, int *i)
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

void handle_redirection(t_command *cmd, char **tokens)
{
    int i = 0;
    if (cmd->redirections)
    {
        free_redirections(cmd->redirections);
        cmd->redirections = NULL;
    }

    while (tokens[i])
        process_redirection_token(cmd, tokens, &i);
}

void free_redirections(t_redirection *redir)
{
    t_redirection *tmp;
    while (redir)
    {
        tmp = redir->next;
        free(redir->filename);
        free(redir);
        redir = tmp;
    }
}

// correct