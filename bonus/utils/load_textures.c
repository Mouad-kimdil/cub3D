/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_textures.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:03:18 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:20:14 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	build_doors(t_cub *cub)
{
	char	**map;
	int		num;
	int		i;
	int		j;

	set_doors_path(cub);
	map = cub->map.map;
	num = 0;
	i = 0;
	while (map[i])
	{
		j = -1;
		while (map[i][++j])
		{
			if (map[i][j] == 'P')
				load_door(cub, i, j);
			else if (map[i][j] == 'H')
				load_hidden_door(cub, i, j);
			if (map[i][j] == 'F')
				load_enemie(cub, i, j, &num);
		}
		i++;
	}
}

void	*routine(void *arg)
{
	t_cub	*cub;
	int		i;

	cub = (t_cub *)arg;
	i = 0;
	while (i < 2)
	{
		load_weapon(cub, i);
		load_move(cub, i);
		i++;
	}
	load_reload(cub);
	load_shot(cub);
	pthread_mutex_lock(&cub->game.load_mutex);
	cub->game.loading_complete = 1;
	pthread_mutex_unlock(&cub->game.load_mutex);
	return (arg);
}

void	load_background(t_cub *cub)
{
	if (pthread_create(&cub->game.thread, NULL, routine, cub) != 0)
		ft_error(cub, 1);
	pthread_detach(cub->game.thread);
}

void	load_textures(t_cub *cub)
{
	pthread_mutex_init(&cub->game.load_mutex, NULL);
	cub->game.loading_complete = 0;
	load_essential(cub);
	load_background(cub);
}

void	load_essential(t_cub *cub)
{
	int	i;

	cub->textures.north.png_texture = mlx_load_png(cub->textures.north.path);
	cub->textures.south.png_texture = mlx_load_png(cub->textures.south.path);
	cub->textures.east.png_texture = mlx_load_png(cub->textures.east.path);
	cub->textures.west.png_texture = mlx_load_png(cub->textures.west.path);
	cub->textures.ceil.png_texture = mlx_load_png(cub->textures.ceil.path);
	cub->textures.floor.png_texture = mlx_load_png(cub->textures.floor.path);
	cub->game.tex = mlx_load_png(cub->game.path);
	if (!cub->textures.north.png_texture || !cub->textures.south.png_texture
		|| !cub->textures.east.png_texture || !cub->textures.west.png_texture
		|| !cub->textures.ceil.png_texture || !cub->textures.floor.png_texture)
		ft_error(cub, 1);
	i = 0;
	while (i < 2)
	{
		cub->hands[i].tex = mlx_load_png(cub->hands[i].path);
		if (!cub->hands[i].tex)
			ft_error(cub, 1);
		i++;
	}
}
