# include "minishell.h"

int  process_all_heredocs_in_pipeline(t_command *cmd, t_heredoc *h)
{
    t_redirection   *redir;
    t_command       *current_cmd;

    current_cmd = cmd;
    while (current_cmd)
    {
        redir = current_cmd->redirections;
        while (redir)
        {
            if (redir->type == REDIR_HEREDOC)
            {
                if (h->count >= h->max)
                {
                    write(2, "minishell: too many heredocs\n", 29);
                    exit(2);
                }
                if (process_single_heredoc(redir, h))
                    return (1);
            }
            redir = redir->next;
        }
        current_cmd = current_cmd->next;
    }
    return (0);
}

void cleanup_heredocs(t_heredoc *h)
{
    int i;

    i = 0;
    while (i < h->count)
    {
        free(h->heredocs[i]);
        i++;
    }
    free(h->heredocs);
}

int handle_heredocs(t_command *cmd)
{
    t_heredoc   h;

    h.count = 0;
    h.max = 16;
    h.heredocs = malloc(sizeof(char *) * (h.max + 1));
    if (!h.heredocs)
        return (1);
    
    if (process_all_heredocs_in_pipeline(cmd, &h))
    {
        cleanup_heredocs(&h);
        return (1);
    }
    
    h.heredocs[h.count] = NULL;
    cleanup_heredocs(&h);
    return (0);
}

void cleanup_heredoc_files(int count)
{
	int		i;
	char	*num;
	char	*filename;

	i = 1;
	while (i <= count)
	{
		num = ft_itoa(i);
		if (!num)
		{
			i++;
			continue;
		}
		filename = ft_strjoin(".heredoc_", num);
		free(num);
		if (filename)
		{
			unlink(filename);
			free(filename);
		}
		i++;
	}
}
