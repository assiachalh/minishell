# include "minishell.h"

static int	is_valid_numeric(const char *str)
{
	int i;

    i = 0;
	if (!str || !str[0])
		return (0);
	if (str[0] == '+' || str[0] == '-')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static int is_valid_number_format(const char *str)
{
    int i;

    i = 0;
    if (str[i] == '-' || str[i] == '+')
        i++;

    if (!str[i])
        return 0;

    while (str[i])
    {
        if (str[i] < '0' || str[i] > '9')
            return 0;
        i++;
    }
    return 1;
}
static int convert_to_long_long(const char *str, long long *value)
{
    int i;
    int sign;
    unsigned long long num;
    int digit;

    i = 0;
    sign = 1;
    num = 0;
    if (str[i] == '-' || str[i] == '+')
    {
        if (str[i] == '-')
            sign = -1;
        i++;
    }
    while (str[i])
    {
        digit = str[i] - '0';
        if ((sign == 1 && num > (9223372036854775807ULL - digit) / 10) ||
            (sign == -1 && num > (9223372036854775808ULL - digit) / 10))
            return 0;
        num = num * 10 + digit;
        i++;
    }
    *value = (sign == 1) ? (long long)num : -(long long)num;
    return 1;
}

int parse_exit_code(const char *str, long long *value)
{
    if (!is_valid_number_format(str))
        return 0;
    return convert_to_long_long(str, value);
}


void	builtin_exit(char **args)
{
	long long code;

	write(1, "exit\n", 5);
	if (!args[1])
		exit(0);
	if (!is_valid_numeric(args[1]) || !parse_exit_code(args[1], &code))
	{
		write(2, "bash: exit: ", 12);
        write(2, args[1], ft_strlen(args[1]));
        write(2, ": numeric argument required\n", 29);
		exit(255);
	}
	if (args[2])
	{
		write(2, "minishell: exit: too many arguments\n", 36);
        return;
	}
	exit((unsigned char)code);
}
