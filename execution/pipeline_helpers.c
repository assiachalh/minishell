# include "minishell.h"

void	handle_single_builtin(t_command *cmd, t_env_manager *mgr)
{
	int saved_stdin = dup(STDIN_FILENO);
	int saved_stdout = dup(STDOUT_FILENO);

	if (saved_stdin == -1 || saved_stdout == -1)
	{
		perror("dup");
		g_exit_status = 1;
		return;
	}
	if (redirections(cmd) == 0)
		handle_builtin(cmd->args, mgr);
	dup2(saved_stdin, STDIN_FILENO);
	dup2(saved_stdout, STDOUT_FILENO);
	close(saved_stdin);
	close(saved_stdout);
}

void	execute_child(t_command *cmd, t_env_manager *mgr, t_pipe_info pipe)
{
	reset_child_signals();
	if (pipe.prev_fd != -1)
		dup2(pipe.prev_fd, STDIN_FILENO);
	if (cmd->next)
		dup2(pipe.pipe_write, STDOUT_FILENO);
	if (cmd->next)
	{
		close(pipe.pipe_read);
		close(pipe.pipe_write);
	}
	if (redirections(cmd) == 0)
		execute_command(cmd, mgr);
	exit(g_exit_status);
}


void	fork_and_execute_command(t_command *cmd, t_env_manager *mgr, t_pipe_info pipe)
{
	pid_t pid = fork();

	if (pid == -1)
	{
		perror("fork");
		g_exit_status = 1;
		return;
	}
	if (pid == 0)
		execute_child(cmd, mgr, pipe);
	else
	{
		if (pipe.prev_fd != -1)
			close(pipe.prev_fd);
		if (cmd->next)
			close(pipe.pipe_write);
	}
}


int	create_pipe(t_command *cmd, int *pipefd)
{
	if (cmd->next)
	{
		if (pipe(pipefd) == -1)
		{
			perror("pipe");
			g_exit_status = 1;
			return (0);
		}
	}
	else
	{
		pipefd[0] = -1;
		pipefd[1] = -1;
	}
	return (1);
}

void	wait_all_children(void)
{
	int status;

	while (wait(&status) > 0)
	{
		if (WIFEXITED(status))
			g_exit_status = WEXITSTATUS(status);
		else
			g_exit_status = 1;
	}
}
