# include "minishell.h"

void handle_builtin(char **args, t_env_manager *mgr)
{
    if (!mgr || !args || !args[0])
        return;

    if (ft_strcmp(args[0], "cd") == 0)
        builtin_cd(args, mgr);
    else if (ft_strcmp(args[0], "echo") == 0)
        builtin_echo(args);
    else if (ft_strcmp(args[0], "pwd") == 0)
        builtin_pwd();
    else if (ft_strcmp(args[0], "env") == 0)
        builtin_env(mgr);
    else if (ft_strcmp(args[0], "export") == 0)
        builtin_export(args, mgr);
    else if (ft_strcmp(args[0], "unset") == 0)
        builtin_unset(args, mgr);
    else if (ft_strcmp(args[0], "exit") == 0)
        builtin_exit(args);
    else
        write(2, "command not found\n", 19);
}

