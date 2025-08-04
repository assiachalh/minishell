# include "minishell.h"

int count_pipeline_commands(t_command *cmd)
{
	int count;

    count = 0;
	while (cmd)
	{
		count++;
		cmd = cmd->next;
	}
	return (count);
}

pid_t *count_and_alloc_pids_array(t_command *cmd, int *cmd_count)
{
	pid_t *pids;

	*cmd_count = count_pipeline_commands(cmd);
	pids = malloc(sizeof(pid_t) * (*cmd_count));
	if (!pids)
	{
		perror("Minishell: malloc");
		return NULL;
	}
	return (pids);
}


int create_pipeline_children(t_command *cmd, t_env_manager *env_mgr, pid_t **pids_out, int *cmd_count_out)
{
	pid_t *pids;
	int prev_fd_read = STDIN_FILENO;
	int last_pid;
	int i;

    last_pid = -1;
    i = 0;
	pids = count_and_alloc_pids_array(cmd, cmd_count_out);
	if (!pids)
		return (1);
	while (cmd)
	{
		if (execute_single_pipeline_command(cmd, env_mgr, &prev_fd_read, &last_pid) == 1)
		{
			free(pids);
			return (1);
		}
		pids[i++] = last_pid;
		cmd = cmd->next;
	}

	*pids_out = pids;
	return (0);
}

void wait_for_pipeline_children(pid_t *pids, int count)
{
	int i = 0;
	int status;

	while (i < count)
	{
		if (waitpid(pids[i], &status, 0) == -1)
			perror("Minishell: waitpid");
		else if (i == count - 1)
		{
			if (WIFEXITED(status))
				g_exit_status = WEXITSTATUS(status);
			else if (WIFSIGNALED(status))
				g_exit_status = 128 + WTERMSIG(status);
		}
		i++;
	}
}

int execute_pipeline(t_pipeline *pipeline, t_env_manager *env_mgr)
{
    pid_t *pids;
    int cmd_count;

    if (!pipeline || !pipeline->commands)
        return (0);
    if (create_pipeline_children(pipeline->commands, env_mgr, &pids, &cmd_count) == 1)
        return (1);
    wait_for_pipeline_children(pids, cmd_count);
    free(pids);
    return (0);
}
