#include "minishell.h"

static char *get_home_path(t_env_manager *mgr)
{
    int i;

    i = 0;
    while (mgr->vars[i])
    {
        if (strncmp(mgr->vars[i], "HOME=", 5) == 0)
            return mgr->vars[i] + 5;
        i++;
    }
    return NULL;
}

void builtin_cd(char **args, t_env_manager *mgr)
{
    char *path;

    if (!args[1])
    {
        path = get_home_path(mgr);
        if (!path)
        {
            write(2, "cd: HOME not set\n", 17);
            return;
        }
    }
    else
    {
        path = args[1];
    }
    if (chdir(path) != 0)
    {
        perror("cd");
        return;
    }
}

