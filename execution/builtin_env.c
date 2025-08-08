# include "minishell.h"

int builtin_env(t_command *cmd, t_env_manager *mgr)
{
    if (cmd->args[1])
    {
        ft_putstr_fd("env: ", 2);
        ft_putstr_fd(cmd->args[1], 2);
        ft_putstr_fd(": No such file or directory\n", 2);
        g_exit_status = 127;
        return (127);
    }
    int i = 0;
    while (mgr->vars[i])
    {
        if (ft_strchr(mgr->vars[i], '='))
        {
            write(1, mgr->vars[i], ft_strlen(mgr->vars[i]));
            write(1, "\n", 1);
        }
        i++;
    }
    g_exit_status = 0;
    return (0);
}
