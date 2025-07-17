# include "minishell.h"

int handle_pipe_error(int prev_fd_read)
{
    perror("Minishell: pipe error");
    if (prev_fd_read != STDIN_FILENO)
        close(prev_fd_read);
    g_exit_status = 1;
    return (1);
}

static int handle_fork_error(int prev_fd_read, int *fd, int is_last_command)
{
    perror("Minishell: fork error");
    if (!is_last_command)
    { 
        close(fd[0]);
        close(fd[1]);
    }
    if (prev_fd_read != STDIN_FILENO)
        close(prev_fd_read);
    g_exit_status = 1;
    return (1);
}

void execute_piped_child_command(t_command *cmd, t_env_manager *env_mgr, int prev_fd_read, int *pipe_fds, int is_last_command)
{
    if (prev_fd_read != STDIN_FILENO)
    {
        if (dup2(prev_fd_read, STDIN_FILENO) == -1) { perror("Minishell: dup2 stdin"); exit(1); }
        close(prev_fd_read);
    }
    if (!is_last_command)
    {
        if (dup2(pipe_fds[1], STDOUT_FILENO) == -1) { perror("Minishell: dup2 stdout"); exit(1); }
        close(pipe_fds[0]);
        close(pipe_fds[1]);
    }
    if (cmd->is_builtin)
    {
        g_exit_status = execute_builtin_with_redirections(cmd, env_mgr);
        exit(g_exit_status);
    }
    else
    {
        execute_child_process(cmd, env_mgr);
        exit(1);
    }
}

void handle_parent_pipe_fds(int *prev_fd_read, int *current_pipe_fds, int is_last_command)
{
    if (*prev_fd_read != STDIN_FILENO)
        close(*prev_fd_read);
    if (!is_last_command)
    {
        close(current_pipe_fds[1]);
        *prev_fd_read = current_pipe_fds[0];
    }
}

int execute_single_pipeline_command(t_command *cmd, t_env_manager *env_mgr, int *prev_fd_read, int *last_pid)
{
    int fd[2];
    int is_last_command = (cmd->next == NULL);
    pid_t pid;

    if (!is_last_command)
    {
        if (pipe(fd) == -1)
            return handle_pipe_error(*prev_fd_read);
    }
    pid = fork();
    if (pid == -1)
        return handle_fork_error(*prev_fd_read, fd, is_last_command);
    else if (pid == 0)
        execute_piped_child_command(cmd, env_mgr, *prev_fd_read, fd, is_last_command);
    else
    {
        handle_parent_pipe_fds(prev_fd_read, fd, is_last_command);
        if (is_last_command)
            *last_pid = pid;
    }
    return (0);
}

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