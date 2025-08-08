# include "minishell.h"

int execute_command(t_command *cmd, t_env_manager *env_mgr)
{
    if (!cmd->args || !cmd->args[0])
    {
        if (cmd->redirections)
            return execute_redirections_only(cmd);
        g_exit_status = 0;
        return (0);
    }

    if (cmd->is_builtin)
    {
        g_exit_status = execute_builtin_with_redirections(cmd, env_mgr);
        return (g_exit_status);
    }

    return execute_external_command(cmd, env_mgr);
}
