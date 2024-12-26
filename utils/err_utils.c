/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   err_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 23:12:49 by hel-asli          #+#    #+#             */
/*   Updated: 2024/12/26 23:13:57 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3D.h"


void ft_exit(const char *msg)
{
        ft_putstr_fd(msg, STDERR_FILENO);
        exit(EXIT_FAILURE);
}
void ft_error(void)
{
        ft_putstr_fd(mlx_strerror(mlx_errno), STDERR_FILENO);
        exit(EXIT_FAILURE);
}
