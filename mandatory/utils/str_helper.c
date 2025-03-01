/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_helper.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/24 20:59:36 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/24 21:00:19 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D.h"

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
