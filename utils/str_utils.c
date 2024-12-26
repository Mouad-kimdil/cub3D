/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 22:56:08 by hel-asli          #+#    #+#             */
/*   Updated: 2024/12/26 23:53:21 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3D.h"

void ft_putstr_fd(const char *str, int fd)
{
        int i;

        i = 0;
        while (str[i])
        {
                write(fd, &str[i], 1);
                i++;
        }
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
