#include "minishell.h"

t_command *create_empty_cmd(void)
{
    t_command *cmd;

    cmd = malloc(sizeof(t_command));
    if (!cmd)
        return (NULL);
    cmd->args = NULL;
    cmd->output_file = NULL;
    cmd->input_file = NULL;
    cmd->append_mode = 0;
    cmd->heredoc_delim = NULL;
    cmd->is_builtin = 0;
    cmd->has_heredoc = 0;
    cmd->heredoc_quoted = 0;
    cmd->builtin_type = NOT_BUILTIN;
    cmd->next = NULL;
    return (cmd);
}

int count_tokens(char **tokens)
{
    int count;

    count = 0;
    while (tokens[count] != NULL)
        count++;
    return (count);
}

int copy_args(t_command *cmd, char **tokens)
{
    int count;
    int i;

    i = 0;
    count = count_tokens(tokens);
    cmd->args = malloc(sizeof(char *) * (count + 1));
    if (!cmd->args)
    {
        return (0);
    }
  	while (i < count)
	{
		cmd->args[i] = ft_strdup(tokens[i]);
		if (!cmd->args[i])
		{
			while (i-- > 0) // hadi badltha
				free(cmd->args[i]);
			free(cmd->args);
			cmd->args = NULL;
			return (0);
		}
		i++;
	}
    cmd->args[count] = NULL;
    return (1);
}
//correct