/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/13 11:26:07 by aschalh           #+#    #+#             */
/*   Updated: 2025/06/13 11:27:33 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	j;
	char	*a;
	size_t	ln;

	if (!s)
		return (NULL);
	ln = ft_strlen(s);
	if (start >= ln)
	{
		a = malloc(1);
		if (!a)
			return (NULL);
		a[0] = '\0';
		return (a);
	}
	if (len > ln - start)
		len = ln - start;
	a = (char *)malloc(len + 1);
	if (!a)
		return (NULL);
	j = 0;
	while (j < len)
		a[j++] = s[start++];
	a[j] = '\0';
	return (a);
}

int	ft_strcmp(const char *s1, const char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s2[i])
	{
		if (s1[i] != s2[i])
			return ((unsigned char)s1[i] - (unsigned char)s2[i]);
		i++;
	}
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}
