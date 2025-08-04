# include "minishell.h"

int	count_total_heredocs(t_command *cmd)
{
	int				count = 0;
	t_redirection	*redir;

	while (cmd)
	{
		redir = cmd->redirections;
		while (redir)
		{
			if (redir->type == REDIR_HEREDOC)
				count++;
			redir = redir->next;
		}
		cmd = cmd->next;
	}
	return (count);
}

int	process_heredoc_line(char *line, char *delimiter, char **content)
{
	char	*temp;
	size_t	len;

	len = ft_strlen(delimiter);
	if (ft_strncmp(line, delimiter, len) == 0
		&& line[len] == '\n' && line[len + 1] == '\0')
	{
		free(line);
		return (1);
	}
	temp = *content;
	if (!*content)
		*content = ft_strdup(line);
	else
		*content = ft_strjoin(*content, line);
	free(temp);
	free(line);
	return (0);
}

char	*read_heredoc_input(char *delimiter)
{
	char	*line;
	char	*content;

	content = NULL;
	while (1)
	{
		write(1, "> ", 2);
		line = get_next_line(STDIN_FILENO);
		if (!line || process_heredoc_line(line, delimiter, &content))
			break;
	}
	return (content);
}

int write_heredoc_to_file(char *content, int id, char **filename)
{
	char	*file;
	char	*num;
	int		fd;

	num = ft_itoa(id);
	if (!num)
		return (1);
	file = ft_strjoin(".heredoc_", num);
	free(num);
	if (!file)
		return (1);
	fd = open(file, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd < 0)
	{
		perror("open");
		free(file);
		return (1);
	}
	if (content)
		write(fd, content, ft_strlen(content));
	close(fd);
	*filename = file;
	return (0);
}

int  process_single_heredoc(t_redirection *redir, t_heredoc *h)
{
    char    *content;
    char    *filename;

    content = read_heredoc_input(redir->filename);
    if (!content && errno == ENOMEM)
        return (1);

    h->heredocs[h->count] = content;

    if (write_heredoc_to_file(content, h->count + 1, &filename))
    {
        free(content);
        return (1);
    }
    
    free(redir->filename);
    redir->filename = filename;
    redir->type = REDIR_INPUT;
    h->count++;
    
    return (0);
}
