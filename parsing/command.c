#include "minishell.h"

t_command *create_empty_cmd(void)
{
    t_command *cmd = malloc(sizeof(t_command));
    if (!cmd)
        return NULL;
    cmd->args = NULL;
    cmd->redirections = NULL;
    cmd->is_builtin = 0;
    cmd->has_heredoc = 0;
    cmd->builtin_type = NOT_BUILTIN;
    cmd->next = NULL;
    return cmd;
}

int count_tokens(char **tokens)
{
    int count = 0;
    while (tokens[count])
        count++;
    return count;
}

void free_args(char **args, int count)
{
    while (--count >= 0)
        free(args[count]);
    free(args);
}

int copy_args(t_command *cmd, char **tokens)
{
    int i = 0;
    int count = count_tokens(tokens);
    cmd->args = malloc(sizeof(char *) * (count + 1));
    if (!cmd->args)
        return 0;
    while (i < count)
    {
        cmd->args[i] = ft_strdup(tokens[i]);
        if (!cmd->args[i])
        {
            free_args(cmd->args, i);
            cmd->args = NULL;
            return 0;
        }
        i++;
    }
    cmd->args[count] = NULL;
    return 1;
}

int count_just_args(char **tokens)
{
    int i = 0;
    int count = 0;
    while (tokens[i])
    {
        if (redirection(tokens[i]) && tokens[i + 1])
            i += 2;
        else
        {
            count++;
            i++;
        }
    }
    return count;
}

void copy_args_skip_redir(t_command *cmd, char **tokens)
{
    int count = count_just_args(tokens);
    int i = 0, j = 0;

    cmd->args = malloc(sizeof(char *) * (count + 1));
    if (!cmd->args)
        return;

    while (tokens[i])
    {
        if (redirection(tokens[i]) && tokens[i + 1])
            i += 2;
        else
        {
            cmd->args[j] = ft_strdup(tokens[i]);
            if (!cmd->args[j])
            {
                free_args(cmd->args, j);
                cmd->args = NULL;
                return;
            }
            j++;
            i++;
        }
    }
    cmd->args[j] = NULL;
}
// correct