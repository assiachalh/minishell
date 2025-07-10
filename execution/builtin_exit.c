#include "minishell.h"

int	builtin_exit(t_command *cmd)
{
	long long	code;

	write(1, "exit\n", 5);
	if (!cmd->args[1])
		exit(0);
	if (!is_valid_numeric(cmd->args[1])
		|| !convert_to_long_long(cmd->args[1], &code))
	{
		write(2, "bash: exit: ", 12);
		write(2, cmd->args[1], ft_strlen(cmd->args[1]));
		write(2, ": numeric argument required\n", 29);
		exit(255);
	}
	if (cmd->args[2])
	{
		write(2, "minishell: exit: too many arguments\n", 36);
		g_exit_status = 1;
		return (1);
	}
	exit((unsigned char)code);
}
