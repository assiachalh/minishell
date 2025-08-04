# include "minishell.h"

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