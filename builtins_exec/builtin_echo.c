# include "minishell.h"

int n_flag(char *arg)
{
    int j;

    j = 1;
    if (arg[0] != '-' || !arg[1])
        return (0);
    while (arg[j])
    {
        if (arg[j] != 'n')
            return (0);
        j++;
    }
    return (j > 1);
}

int builtin_echo(char **args)
{
    int i;
    int new_line;

    new_line = 1;
    i = 1;
    while (args[i] && n_flag(args[i]))
    {
        new_line = 0;
        i++;
    }
    while (args[i])
    {
        write(1, args[i], ft_strlen(args[i]));
        if (args[i + 1])
            write(1, " ", 1);
        i++;
    }
    if (new_line)
        write(1, "\n", 1);
    g_exit_status = 0;
    return (0);
}

