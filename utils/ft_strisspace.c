# include "minishell.h"

int ft_strisspace(const char *str)
{
    if (!str)
        return (1);
    while (*str)
    {
        if (!ft_isspace((unsigned char)*str))
            return (0);
        str++;
    }
    return (1);
}
