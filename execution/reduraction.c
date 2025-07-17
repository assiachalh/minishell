# include "minishell.h"

void report_redirection_error(const char *filename)
{
    ft_putstr_fd("bash: ", 2);
    ft_putstr_fd(filename, 2);
    ft_putstr_fd(": ", 2);
    ft_putstr_fd(strerror(errno), 2);
    ft_putstr_fd("\n", 2);
}

int handle_output_stream_redirection(t_redirection *redir)
{
    int fd;
    
    fd = open(redir->filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1)
    {
        report_redirection_error(redir->filename);
        g_exit_status = 1;
        return (-1);
    }
    if (dup2(fd, STDOUT_FILENO) == -1)
    {
        report_redirection_error(redir->filename);
        close(fd);
        g_exit_status = 1;
        return (-1);
    }
    close(fd);
    return (0);
}
int handle_input_stream_redirection(t_redirection *redir)
{
    int fd;
    
    fd = open(redir->filename, O_RDONLY);
    if (fd == -1)
    {
        report_redirection_error(redir->filename);
        g_exit_status = 1;
        return (-1);
    }
    if (dup2(fd, STDIN_FILENO) == -1)
    {
        report_redirection_error(redir->filename);
        close(fd);
        g_exit_status = 1;
        return (-1);
    }
    close(fd);
    return (0);
}

int handle_append_redirection(t_redirection *redir)
{
    int fd;
    
    fd = open(redir->filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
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
        return (0); // Should not happen if called correctly

    if (redir->type == REDIR_INPUT)
    {
        if (handle_input_stream_redirection(redir) != 0)
            return (-1);
    }
    else if (redir->type == REDIR_OUTPUT)
    {
        if (handle_output_stream_redirection(redir) != 0)
            return (-1);
    }
    else if (redir->type == REDIR_APPEND)
    {
        if (handle_append_redirection(redir) != 0)
            return (-1);
    }
    // else if (redir->type == REDIR_HEREDOC)
    // {
    //     if (dup2(redir->heredoc_fd, STDIN_FILENO) == -1)
    //     {
    //         perror("minishell: dup2 for heredoc");
    //         g_exit_status = 1;
    //         return (-1);
    //     }
    //     close(redir->heredoc_fd); // Close the original heredoc_fd after dup2
    // }
    return (0);
}

int execute_redirections(t_command *cmd)
{
    t_redirection *current_redir;
    int status = 0;

    current_redir = cmd->redirections;
    while (current_redir)
    {
        if (apply_redirection(current_redir) != 0)
        {
            status = -1;
            break; 
        }
        current_redir = current_redir->next;
    }
    return (status);
}
