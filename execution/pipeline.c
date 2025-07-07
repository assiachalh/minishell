# include "minishell.h"

void	execute_pipeline(t_command *cmd_list, t_env_manager *mgr)
{
	t_command *current = cmd_list;
	int pipefd[2];
	t_pipe_info pipe;

	pipe.prev_fd = -1;
	if (current && current->next == NULL && current->is_builtin)
	{
		handle_single_builtin(current, mgr);
		return;
	}
	while (current)
	{
		if (!create_pipe(current, pipefd))
			return;
		pipe.pipe_read = pipefd[0];
		pipe.pipe_write = pipefd[1];
		fork_and_execute_command(current, mgr, pipe);
		pipe.prev_fd = pipefd[0];
		current = current->next;
	}
	wait_all_children();
}
