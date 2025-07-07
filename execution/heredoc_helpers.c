# include "minishell.h"

int is_heredoc_delimiter(char *line, char *delimiter, int quoted)
{
    if (!line || !delimiter)
        return (0);
    if (!quoted && ft_strcmp(line, delimiter) == 0)
        return (1);
    if (quoted && ft_strncmp(line, delimiter, ft_strlen(delimiter)) == 0
        && line[ft_strlen(delimiter)] == '\0')
        return (1);
    return (0);
}

int read_heredoc(char *delimiter, int quoted)
{
    int pipefd[2];
    char *line;

    if (pipe(pipefd) == -1)
    {
        perror("pipe");
        return (-1);
    }
    while (1)
    {
        line = readline("> ");
        if (!line)
            break;
        if (is_heredoc_delimiter(line, delimiter, quoted))
        {
            free(line);
            break;
        }
        write(pipefd[1], line, ft_strlen(line));
        write(pipefd[1], "\n", 1);
        free(line);
    }
    close(pipefd[1]);
    return pipefd[0];
}

int handle_heredoc_input(t_command *cmd)
{
    int fd;

    if (!cmd->has_heredoc)
        return (0);
    fd = read_heredoc(cmd->heredoc_delim, cmd->heredoc_quoted);
    if (fd == -1)
    {
        g_exit_status = 1;
        return (1);
    }
    dup2(fd, STDIN_FILENO);
    close(fd);
    return (0);
}
