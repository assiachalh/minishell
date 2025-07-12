#include "minishell.h"

static char	*get_home_path(t_env_manager *mgr)
{
	int	i;

	i = 0;
	while (mgr->vars[i])
	{
		if (ft_strncmp(mgr->vars[i], "HOME=", 5) == 0)
			return (mgr->vars[i] + 5);
		i++;
	}
	return (NULL);
}

int builtin_cd(t_command *cmd, t_env_manager *mgr)
{
    char *path;
    int ret;

    if (!cmd->args[1] || ft_strcmp(cmd->args[1], "~") == 0)
    {
        path = get_home_path(mgr);
        if (!path || *path == '\0')
        {
            ft_putstr_fd("bash: cd: HOME not set\n", 2);
            g_exit_status = 1;
            return (1);
        }
    }
    else
        path = cmd->args[1];
    ret = chdir(path);
    if (ret != 0)
    {
        report_redirection_error(path);
		g_exit_status = 1;
        return (1);
    }
    g_exit_status = 0;
    return (0);
}
