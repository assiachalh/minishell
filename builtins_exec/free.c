# include "minishell.h"

void free_env_manager(t_env_manager *mgr)
{
    int i;

    i = 0;
    while (i < mgr->count)
    {
        free(mgr->vars[i]);
        i++;
    }
    free(mgr->vars);
    free(mgr);
}

void free_partial_vars(char **vars, int count)
{
    int i;

    i = 0;
    while (i < count)
    {
        free(vars[i]);
        i++;
    }
    free(vars);
}

void	free_tokens(t_token *head)
{
	t_token	*temp;

	while (head)
	{
		temp = head;
		head = head->next;
		free(temp->value);
		free(temp);
	}
}

void free_commands (t_command *cmd)
{
    t_command *next;
    int i;

    while (cmd)
    {
        next = cmd->next;
        if (cmd->args)
        {
            i = 0;
            while(cmd->args[i])
            {
                free(cmd->args[i]);
                i++;
            }
            free(cmd->args);
        }
        if (cmd->input_file)
            free(cmd->input_file);
        if (cmd->output_file)
            free(cmd->output_file);
        if (cmd->heredoc_delim)
            free(cmd->heredoc_delim);
        free(cmd);
        cmd = next;
    }
}

void	free_split(char **arr)
{
	int	i = 0;
	while (arr[i])
		free(arr[i++]);
	free(arr);
}
