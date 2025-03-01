/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_utils2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:08:59 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:22:41 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

int	str_include(char *str, char c)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == c)
			return (1);
		i++;
	}
	return (0);
}

char	*ft_strrchr(char *s, int c)
{
	unsigned char	a;
	size_t			len;

	if (!*s && c == 0)
		return ((char *)s);
	len = ft_strlen(s) + 1;
	a = (unsigned char)c;
	while (len--)
	{
		if (*(s + len) == a)
			return ((char *)s + len);
	}
	return (NULL);
}

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i] && i < n)
		i++;
	return (s1[i] - s2[i]);
}

int	ft_is_space(char c)
{
	return (c == 32 || c == '\t');
}
