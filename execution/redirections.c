# include "minishell.h"

int	handle_open_error(const char *filename)
{
	if (errno == ENOENT)
	{
		write(2, filename, strlen(filename));
		write(2, ": command not found\n", 20);
		g_exit_status = 127;
	}
	else if (errno == EACCES)
	{
		write(2, filename, strlen(filename));
		write(2, ": Permission denied\n", 21);
		g_exit_status = 126;
	}
	else if (errno == EISDIR)
	{
		write(2, filename, strlen(filename));
		write(2, ": Is a directory\n", 17);
		g_exit_status = 126;
	}
	else
	{
		perror(filename);
		g_exit_status = 1;
	}
	return (1);
}


int handle_input_redirection(t_command *cmd)
{
    int fd;
	int dup;
    
    if (!cmd->input_file || strlen(cmd->input_file) == 0)
        return (0);    
    fd = open(cmd->input_file, O_RDONLY);
    if (fd == -1)
        return (handle_open_error(cmd->input_file));
	dup = dup2(fd, STDIN_FILENO);
    if (dup == -1)
	{
        perror("dup2");
        close(fd);
        g_exit_status = 1;
        return (1);
    }
    close(fd);
    return (0);
}

int handle_output_redirection(t_command *cmd)
{
    int fd;
    
    if (!cmd->output_file || strlen(cmd->output_file) == 0)
        return (0); 
    if (cmd->append_mode)
        fd = open(cmd->output_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
    else
        fd = open(cmd->output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644); 
    if (fd == -1)
        return (handle_open_error(cmd->output_file));
    
    if (dup2(fd, STDOUT_FILENO) == -1)
	{
        perror("dup2");
        close(fd);
        g_exit_status = 1;
        return (1);
    }
    close(fd);
    return (0);
}

int redirections(t_command *cmd)
{
    if (handle_input_redirection(cmd))
        return (1);
    if (handle_output_redirection(cmd))
        return (1);
    return (0);
}
