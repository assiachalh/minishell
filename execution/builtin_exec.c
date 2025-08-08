#include "minishell.h"

int execute_builtin(t_command *cmd, t_env_manager *mgr)
{
    if (!mgr || !cmd || !cmd->args || !cmd->args[0])
        return (1);

    if (ft_strcmp(cmd->args[0], "cd") == 0)
        return builtin_cd(cmd, mgr);
    else if (ft_strcmp(cmd->args[0], "echo") == 0)
        return builtin_echo(cmd);
    else if (ft_strcmp(cmd->args[0], "pwd") == 0)
        return builtin_pwd();
    else if (ft_strcmp(cmd->args[0], "env") == 0)
        return builtin_env(cmd, mgr);
    else if (ft_strcmp(cmd->args[0], "export") == 0)
        return builtin_export(cmd, mgr);
    else if (ft_strcmp(cmd->args[0], "unset") == 0)
        return builtin_unset(cmd, mgr);
    else if (ft_strcmp(cmd->args[0], "exit") == 0)
        return builtin_exit(cmd);
    return (0); 
}
