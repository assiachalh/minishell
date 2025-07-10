#include "minishell.h"

void handle_builtin(t_command *cmd, t_env_manager *mgr)
{
    if (!mgr || !cmd || !cmd->args || !cmd->args[0])
        return;
    if (ft_strcmp(cmd->args[0], "cd") == 0)
        builtin_cd(cmd, mgr);
    else if (ft_strcmp(cmd->args[0], "echo") == 0)
        builtin_echo(cmd);
    else if (ft_strcmp(cmd->args[0], "pwd") == 0)
        builtin_pwd();
    else if (ft_strcmp(cmd->args[0], "env") == 0)
        builtin_env(mgr);
    else if (ft_strcmp(cmd->args[0], "export") == 0)
        builtin_export(cmd, mgr);
    else if (ft_strcmp(cmd->args[0], "unset") == 0)
        builtin_unset(cmd, mgr);
    else if (ft_strcmp(cmd->args[0], "exit") == 0)
        builtin_exit(cmd);
}

