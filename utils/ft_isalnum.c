# include "minishell.h"

int	ft_isalnum(int c)
{
	unsigned char	x;

	x = (unsigned char)c;
	if ((x >= 'A' && x <= 'Z') || (x >= 'a' && x <= 'z') || (x >= '0'
			&& x <= '9'))
		return (1);
	else
		return (0);
}
