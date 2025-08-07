/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 20:25:56 by aschalh           #+#    #+#             */
/*   Updated: 2025/08/06 21:33:01 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	count_size(int n)
{
	int	i;

	i = 0;
	if (n <= 0)
		i = 1;
	while (n != 0)
	{
		n = n / 10;
		i++;
	}
	return (i);
}

static char	*is_number(long num, int count, int n)
{
	char	*dst;
	int		i;

	dst = (char *)malloc((count + 1) * sizeof(char));
	if (!dst)
		return (NULL);
	dst[count] = '\0';
	if (num < 0)
	{
		dst[0] = '-';
		num = -num;
	}
	i = count - 1;
	while (num > 0)
	{
		dst[i--] = (num % 10) + '0';
		num = num / 10;
	}
	if (n == 0)
		dst[0] = '0';
	return (dst);
}

char	*ft_itoa(int n)
{
	int		count;
	long	num;

	num = n;
	count = count_size(num);
	if (n == 0)
		count = 1;
	return (is_number(num, count, n));
}

ssize_t	ft_atoi(const char *str)
{
	int		i;
	ssize_t	sign;
	ssize_t	j;

	i = 0;
	sign = 1;
	j = 0;
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = sign * (-1);
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		j = j * 10 + (str[i] - '0');
		i++;
	}
	return (j * sign);
}

int	withspace(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (!ft_isspace(line[i]))
			return (0);
		i++;
	}
	return (1);
}
