# include "minishell.h"

void report_redirection_error(const char *filename)
{
    ft_putstr_fd("Minishell: ", 2);
    ft_putstr_fd(filename, 2);
    ft_putstr_fd(": ", 2);
    ft_putstr_fd(strerror(errno), 2);
    ft_putstr_fd("\n", 2);
}

int handle_output_stream_redirection(t_redirection *redir)
{
    int fd = open(redir->filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1)
    {
        report_redirection_error(redir->filename);
        g_exit_status = 1;
        return -1;
    }
    if (dup2(fd, STDOUT_FILENO) == -1)
    {
        report_redirection_error(redir->filename);
        close(fd);
        g_exit_status = 1;
        return -1;
    }
    close(fd);
    return 0;
}

int handle_input_stream_redirection(t_redirection *redir)
{
    int fd = open(redir->filename, O_RDONLY);
    if (fd == -1)
    {
        // This is where the error is reported
        report_redirection_error(redir->filename);
        g_exit_status = 1;
        return -1;
    }
    if (dup2(fd, STDIN_FILENO) == -1)
    {
        report_redirection_error(redir->filename);
        close(fd);
        g_exit_status = 1;
        return -1;
    }
    close(fd);
    return 0;
}
int handle_append_redirection(t_redirection *redir)
{
    int fd = open(redir->filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd == -1)
    {
        report_redirection_error(redir->filename);
        g_exit_status = 1;
        return -1;
    }
    if (dup2(fd, STDOUT_FILENO) == -1)
    {
        report_redirection_error(redir->filename);
        close(fd);
        g_exit_status = 1;
        return -1;
    }
    close(fd);
    return 0;
}

int apply_redirection(t_redirection *redir)
{
    if (!redir)
        return 0;

    if (redir->type == REDIR_INPUT)
        return handle_input_stream_redirection(redir);
    else if (redir->type == REDIR_OUTPUT)
        return handle_output_stream_redirection(redir);
    else if (redir->type == REDIR_APPEND)
        return handle_append_redirection(redir);

    return 0;
}

int execute_redirections(t_command *cmd)
{
    t_redirection *last_input = NULL;
    t_redirection *current = cmd->redirections;

    while (current)
    {
        if (current->type == REDIR_INPUT)
            last_input = current;
        else
        {
            if (apply_redirection(current) != 0)
                return -1;
        }
        current = current->next;
    }
    if (last_input && handle_input_stream_redirection(last_input) != 0)
        return -1;
    return 0;
}
