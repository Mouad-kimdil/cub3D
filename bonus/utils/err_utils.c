/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   err_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shisui <shisui@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 23:12:49 by hel-asli          #+#    #+#             */
/*   Updated: 2025/01/06 11:27:24 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void ft_exit(const char *msg, t_cub *cub, int flag)
{
        if (flag)
                clean_cub(cub);
        ft_putstr_fd(msg, STDERR_FILENO);
        exit(EXIT_FAILURE);
}

void ft_error(t_cub *cub, int flag)
{
        if (flag)
                clean_cub(cub);
        ft_putstr_fd(mlx_strerror(mlx_errno), STDERR_FILENO);
        exit(EXIT_FAILURE);
}
