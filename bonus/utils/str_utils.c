/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 22:56:08 by hel-asli          #+#    #+#             */
/*   Updated: 2025/01/06 11:28:16 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void ft_putstr_fd(const char *str, int fd)
{
        int i;

        i = 0;
        while (str[i])
        {
                if (write(fd, &str[i], 1) < 0)
                        return ;
                i++;
        }
}

int     starts_with(char *line, char *str)
{
        int i;

        i = 0;
        while (line[i] && str[i] && str[i] == line[i])
        {
                i++;
        }
        if (i == ft_strlen(str) && (line[i] == 32 || line[i] == '\t'))
                return (1);
        return (0);
}

int     ft_strcmp(const char *s1, const char *s2)
{
        int i;
        i = 0;
        while (s1[i] && s2[i] && s1[i] == s2[i])
        {
                i++;
        }
        return (s1[i] - s2[i]);
}

int     ft_is_space(char c)
{
        return (c == 32 || c == '\t');
}

int     ft_strncmp(const char *s1, const char *s2, size_t n)
{
        size_t i;

        i = 0;
        while (s1[i] && s2[i] && s1[i] == s2[i] && i < n)
        {
                i++;
        }
        return (s1[i] - s2[i]);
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

int     str_include(char *str, char c)
{
        int i = 0;
        while (str[i])
        {
                if (str[i] == c)
                        return (1);
                i++;
        }
        return (0);
}
