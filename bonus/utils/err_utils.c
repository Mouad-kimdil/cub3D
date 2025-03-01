/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   err_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:04:17 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 19:13:03 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	ft_exit(const char *msg, t_cub *cub, int flag)
{
	if (flag)
		clean_cub(cub);
	ft_putstr_fd(msg, STDERR_FILENO);
	exit(EXIT_FAILURE);
}

void	ft_error(t_cub *cub, int flag)
{
	if (flag)
		clean_cub(cub);
	ft_putstr_fd(mlx_strerror(mlx_errno), STDERR_FILENO);
	exit(EXIT_FAILURE);
}

void	cleanup(t_cub *cub)
{
	mlx_close_window(cub->mlx);
	mlx_delete_image(cub->mlx, cub->img);
	mlx_delete_image(cub->mlx, cub->minimap.img);
	mlx_terminate(cub->mlx);
	clean_cub(cub);
	exit(EXIT_SUCCESS);
}

void	err_exit(char *str)
{
	ft_putstr_fd(str, STDERR_FILENO);
	exit(EXIT_FAILURE);
}

void	exit_invalid_config(t_cub *cub)
{
	free_line(&cub->map.line);
	ft_exit(INV_TEXTURE_COLOR, cub, 1);
}
