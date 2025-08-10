#include "minishell.h"

int count_total_heredocs(t_command *cmd)
{
	int count = 0;
	t_redirection *redir;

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

int process_heredoc_line(char *line, char *delimiter, char **content)
{
	char *temp;
	size_t len;

	len = ft_strlen(delimiter);
	if (ft_strncmp(line, delimiter, len) == 0 && line[len] == '\n' && line[len + 1] == '\0')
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

char *read_heredoc_input(char *delimiter, t_env_manager *mgr)
{
	char *line;
	char *content;
	char *expanded_line;
	char *temp;
	size_t len;
	int initial_exit_status;

	content = NULL;
	len = ft_strlen(delimiter);
	initial_exit_status = g_exit_status;
	setup_heredoc_signals();

	while (1)
	{
		write(1, "> ", 2);
		line = get_next_line(STDIN_FILENO);
		if (g_exit_status == 130 && initial_exit_status != 130)
		{
			if (content)
				free(content);
			if (line)
				free(line);
			setup_parent_signals();
			return (NULL);
		}
		if (!line && errno == EINTR && g_exit_status == 130)
		{
			if (content)
				free(content);
			setup_parent_signals();
			return (NULL);
		}
		if (!line)
			break;
		if (ft_strncmp(line, delimiter, len) == 0 &&
			line[len] == '\n' && line[len + 1] == '\0')
		{
			free(line);
			break;
		}
		if (mgr && strchr(line, '$'))
		{
			expanded_line = expand_variable(line, 0, mgr);
			free(line);
			line = expanded_line;
		}
		temp = content;
		if (!content)
			content = ft_strdup(line);
		else
			content = ft_strjoin(content, line);
		free(temp);
		free(line);
	}
	setup_parent_signals();
	return (content);
}

int write_heredoc_to_file(char *content, int id, char **filename)
{
	char *file;
	char *num;
	int fd;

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

int process_single_heredoc(t_redirection *redir, t_heredoc *h, t_env_manager *mgr)
{
	char *content;
	char *filename;

	content = read_heredoc_input(redir->filename, mgr);
	if (!content && g_exit_status == 130)
	{
		return (1);
	}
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
