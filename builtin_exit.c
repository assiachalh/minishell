# include "minishell.h"

static int is_numeric(const char *str)
{
    int i = 0;

    if (!str || *str == '\0')
        return 0;

    if (str[0] == '+' || str[0] == '-')
        i++;

    if (!str[i])
        return 0; // "+" or "-" only is invalid

    while (str[i])
    {
        if (!isdigit(str[i]))
            return 0;
        i++;
    }
    return 1;
}

static long long ft_atoll(const char *str)
{
    long long result = 0;
    int sign = 1;
    int i = 0;

    if (str[0] == '-')
    {
        sign = -1;
        i++;
    }
    else if (str[0] == '+')
    {
        i++;
    }

    while (str[i])
    {
        result = result * 10 + (str[i] - '0');
        i++;
    }
    return sign * result;
}

void builtin_exit(char **args)
{
    long long exit_code = 0;

    write(1, "exit\n", 5);

    if (!args[1])
    {
        exit(0);
    }
    else if (!is_numeric(args[1]))
    {
        write(2, "minishell: exit: numeric argument required\n", 43);
        exit(2);
    }
    else if (args[2])
    {
        write(2, "minishell: exit: too many arguments\n", 36);
        return; // do not exit, just return error
    }
    else
    {
        exit_code = ft_atoll(args[1]);

        // Mimic bash behavior: exit code is modulo 256 (unsigned char)
        exit((unsigned char)exit_code);
    }
}
