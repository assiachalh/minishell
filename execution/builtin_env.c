# include "minishell.h"

int builtin_env(t_env_manager *mgr)
{
    int i;

    i = 0;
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