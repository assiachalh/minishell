#include "minishell.h"

static void remove_var(t_env_manager *mgr, char *arg)
{
	int		j;
	size_t	key_len;

	j = 0;
	key_len = ft_strlen(arg);
	while (j < mgr->count)
	{
		if (ft_strncmp(mgr->vars[j], arg, key_len) == 0 &&
			(mgr->vars[j][key_len] == '=' || mgr->vars[j][key_len] == '\0'))
		{
			free(mgr->vars[j]);
			while (j < mgr->count - 1)
			{
				mgr->vars[j] = mgr->vars[j + 1];
				j++;
			}
			mgr->vars[mgr->count - 1] = NULL;
			mgr->count--;
			return ;
		}
		j++;
	}
}

int	builtin_unset(t_command *cmd, t_env_manager *mgr)
{
	int	i;

	i = 1;
	while (cmd->args[i])
	{
		if (!is_valid_identifier(cmd->args[i]) || ft_strchr(cmd->args[i], '='))
		{
			write(2, "bash: unset: `", 15);
			write(2, cmd->args[i], ft_strlen(cmd->args[i]));
			write(2, "': not a valid identifier\n", 27);
		}
		else
			remove_var(mgr, cmd->args[i]);
		i++;
	}
	g_exit_status = 0;
	return (0);
}
