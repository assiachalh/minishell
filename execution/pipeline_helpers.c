# include "minishell.h"

int handle_pipe_error(int prev_fd_read)
{
    perror("Minishell: pipe error");
    if (prev_fd_read != STDIN_FILENO)
        close(prev_fd_read);
    g_exit_status = 1;
    return (1);
}

int handle_fork_error(int prev_fd_read, int *fd, int is_last_command)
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
