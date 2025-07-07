#include "minishell.h"

static char *get_home_path(t_env_manager *mgr)
{
    int i;

    i = 0;
    while (mgr->vars[i])
    {
        if (ft_strncmp(mgr->vars[i], "HOME=", 5) == 0)
            return (mgr->vars[i] + 5);
        i++;
    }
    return (NULL);
}

int builtin_cd(char **args, t_env_manager *mgr)
{
    char *path;

    if (!args[1])
    {
        path = get_home_path(mgr);
        if (!path)
        {
            write(2, "cd: HOME not set\n", 17);
            g_exit_status = 1;
            return (1);
        }
    }
    else
        path = args[1];

    if (chdir(path) != 0)
    {
        perror("cd");
        g_exit_status = 1;
        return (1);
    }
    g_exit_status = 0;
    return (0);
}

