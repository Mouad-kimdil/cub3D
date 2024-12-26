/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 22:56:08 by hel-asli          #+#    #+#             */
/*   Updated: 2024/12/26 22:58:25 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3D.h"

size_t ft_strlen(const char *str)
{
        size_t i;

        i = 0;
        while (str[i] != '\0')
                i++;
        return (i);
}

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
