# include "minishell.h"

int execute_builtin_with_redirections(t_command *cmd, t_env_manager *env_mgr)
{
    int original_stdin;
    int original_stdout;
    int exit_status;
    
    original_stdin = dup(STDIN_FILENO);
    original_stdout = dup(STDOUT_FILENO);
    if (original_stdin == -1 || original_stdout == -1)
    {
        perror("Minishell: dup error");
        return (1);
    }
    if (execute_redirections(cmd) != 0)
    {
        dup2(original_stdin, STDIN_FILENO);
        dup2(original_stdout, STDOUT_FILENO);
        close(original_stdin);
        close(original_stdout);
        return (1);
    }
    exit_status = execute_builtin(cmd, env_mgr);
    if (dup2(original_stdin, STDIN_FILENO) == -1 || dup2(original_stdout, STDOUT_FILENO) == -1)
        perror("Minishell: failed to restore IO");
    close(original_stdin);
    close(original_stdout);
    return (exit_status);
}

void execute_child_process(t_command *cmd, t_env_manager *env_mgr)
{
    char *path;

    setup_child_signals();
    if (execute_redirections(cmd) != 0)
        exit(g_exit_status);
    path = get_path(cmd->args[0], env_mgr);
    if (!path)
    {
        ft_putstr_fd("bash: ", 2);
        ft_putstr_fd(cmd->args[0], 2);
        ft_putstr_fd(": command not found\n", 2);
        exit(127);
    }
    execve(path, cmd->args, env_mgr->vars);
    report_redirection_error(cmd->args[0]);
    free(path);
    if (errno == ENOENT)
        exit(127);
    else if (errno == EACCES || errno == EISDIR)
        exit(126);
    else
        exit(1);
}

int handle_parent_wait(pid_t pid, int *status)
{
    if (waitpid(pid, status, 0) == -1)
    {
        perror("Minishell: waitpid error");
        g_exit_status = 1;
        return (1);
    }
    if (WIFEXITED(*status))
    {
        g_exit_status = WEXITSTATUS(*status);
        return (g_exit_status);
    }
    else if (WIFSIGNALED(*status))
    {
        g_exit_status = WTERMSIG(*status) + 128;
        return (g_exit_status);
    }
    g_exit_status = 0;
    return (0);
}

int execute_external_command(t_command *cmd, t_env_manager *env_mgr)
{
    pid_t pid;
    int status;

    pid = fork();
    if (pid == -1)
    {
        perror("Minishell: fork error");
        g_exit_status = 1;
        return (1);
    }
    else if (pid == 0)
    {
        if (execute_redirections(cmd) != 0)
        {
            perror("Minishell: redirection error");
            exit(1);
        }
        execute_child_process(cmd, env_mgr);
        exit(1);
    }
    else
        return (handle_parent_wait(pid, &status));
}

int execute_command(t_command *cmd, t_env_manager *env_mgr)
{
    if (!cmd->args || !cmd->args[0])
    {
        g_exit_status = 0;
        return (0);
    }
    if (cmd->is_builtin)
    {
        g_exit_status = execute_builtin_with_redirections(cmd, env_mgr);
        return (g_exit_status);
    }
    else
        return (execute_external_command(cmd, env_mgr));
}

