#include "minishell.h"

int redirection(char *token)
{
    if (!token)
        return (0);

    if (ft_strcmp(token, "<") == 0)
        return (1);
    if (ft_strcmp(token, ">") == 0)
        return (1);
    if (ft_strcmp(token, "<<") == 0)
        return (1);
    if (ft_strcmp(token, ">>") == 0)
        return (1);
    return (0);
}

static void process_redirection_token(t_command *cmd, char **tokens, int *i)
{
    if (ft_strcmp(tokens[*i], "<") == 0 && tokens[*i + 1])
    {
        if (cmd->input_file)
            free(cmd->input_file);
        cmd->input_file = ft_strdup(tokens[*i + 1]);
        *i += 2;
    }
    else if (ft_strcmp(tokens[*i], ">") == 0 && tokens[*i + 1])
    {
        if (cmd->output_file)
            free(cmd->output_file);
        cmd->output_file = ft_strdup(tokens[*i + 1]);
        cmd->append_mode = 0;
        *i += 2;
    }
    else if (ft_strcmp(tokens[*i], ">>") == 0 && tokens[*i + 1])
    {
        if (cmd->output_file)
            free(cmd->output_file);
        cmd->output_file = ft_strdup(tokens[*i + 1]);
        cmd->append_mode = 1;
        *i += 2;
    }
    else if (ft_strcmp(tokens[*i], "<<") == 0 && tokens[*i + 1])
    {
        if (cmd->heredoc_delim)
            free(cmd->heredoc_delim);
        cmd->heredoc_delim = ft_strdup(tokens[*i + 1]);
        *i += 2;
    }
    else
        (*i)++;
}

void handle_redirection(t_command *cmd, char **tokens)
{
    int i;

    i = 0;
    while (tokens[i])
        process_redirection_token(cmd, tokens, &i);
}

int count_just_args(char **tokens)
{
    int count;
    int i;

    count = 0;
    i = 0;
    while (tokens[i])
    {
        if (redirection(tokens[i]))
        {
            if (tokens[i + 1])
                i += 2;
            else
                break;
        }
        else
        {
            count++;
            i++;
        }
    }
    return (count);
}

void copy_args_skip_redir(t_command *cmd, char **tokens)
{
    int count_args;
    int i;
    int args_index;

    count_args = count_just_args(tokens);
    if (count_args == 0)
    {
        cmd->args = malloc(sizeof(char *) * 1);
        if (cmd->args)
            cmd->args[0] = NULL;
        return;
    }
    i = 0;
    args_index = 0;
    cmd->args = malloc(sizeof(char *) * (count_args + 1));
    if (!cmd->args)
        return;
    while (tokens[i])
    {
        if (redirection(tokens[i]))
        {
            if (tokens[i + 1])
                i += 2;
            else
                break;
        }
        else
        {
            cmd->args[args_index] = ft_strdup(tokens[i]);
            if (!cmd->args[args_index])
            {
                while (--args_index >= 0)
                    free(cmd->args[args_index]);
                free(cmd->args);
                cmd->args = NULL;
                return;
            }
            args_index++;
            i++;
        }
    }
    cmd->args[args_index] = NULL;
}
//correct