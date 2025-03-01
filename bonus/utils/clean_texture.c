/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_texture.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:04:36 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:16:55 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	clean_directions(t_cub *cub)
{
	ft_free((void **)&cub->direction.dir);
	ft_free((void **)&cub->direction.dir_x);
	ft_free((void **)&cub->direction.dir_y);
	ft_free((void **)&cub->direction.plane_x);
	ft_free((void **)&cub->direction.plane_y);
}

void	clean_texture(t_cub *cub)
{
	ft_free((void **)&cub->textures.north.path);
	ft_free((void **)&cub->textures.south.path);
	ft_free((void **)&cub->textures.west.path);
	ft_free((void **)&cub->textures.east.path);
	ft_free((void **)&cub->textures.ceil.path);
	ft_free((void **)&cub->textures.floor.path);
	if (cub->textures.east.png_texture)
		mlx_delete_texture(cub->textures.east.png_texture);
	if (cub->textures.west.png_texture)
		mlx_delete_texture(cub->textures.west.png_texture);
	if (cub->textures.south.png_texture)
		mlx_delete_texture(cub->textures.north.png_texture);
	if (cub->textures.south.png_texture)
		mlx_delete_texture(cub->textures.south.png_texture);
	if (cub->textures.ceil.png_texture)
		mlx_delete_texture(cub->textures.ceil.png_texture);
	if (cub->textures.floor.png_texture)
		mlx_delete_texture(cub->textures.floor.png_texture);
}

void	clean_shot(t_cub *cub)
{
	int	i;
	int	j;

	i = 0;
	while (i < 2)
	{
		j = 0;
		while (j < cub->shot[i].num_of_frames)
		{
			ft_free((void **)&cub->shot[i].path[j]);
			if (cub->shot[i].frames[j])
				mlx_delete_texture(cub->shot[i].frames[j]);
			j++;
		}
		i++;
	}
}
