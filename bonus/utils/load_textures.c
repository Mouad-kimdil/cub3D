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

	map = cub->map.map;
	num = 0;
	cub->secrets_total = 0;
	i = 0;
	while (map[i])
	{
		j = -1;
		while (map[i][++j])
		{
			if (map[i][j] == 'P')
				load_door(cub, i, j);
			else if (map[i][j] == 'H')
			{
				load_hidden_door(cub, i, j);
				cub->secrets_total++;
			}
			else if (map[i][j] == 'F')
				load_enemie(cub, i, j, &num);
		}
		i++;
	}
	cub->total_enemies = num;
}

void	load_background(t_cub *cub)
{
	int	i;

	i = 0;
	while (i < NUM_LOADERS)
	{
		cub->game.loaders[i].cub = cub;
		cub->game.loaders[i].id = i;
		if (pthread_create(&cub->game.threads[i], NULL, loader_routine,
				&cub->game.loaders[i]) != 0)
			ft_error(cub, 1);
		cub->game.started++;
		i++;
	}
}

void	join_loaders(t_cub *cub)
{
	while (cub->game.started > 0)
	{
		cub->game.started--;
		pthread_join(cub->game.threads[cub->game.started], NULL);
	}
}

void	load_textures(t_cub *cub)
{
	pthread_mutex_init(&cub->game.load_mutex, NULL);
	cub->game.loading_complete = 0;
	cub->game.total = total_frames(cub);
	load_essential(cub);
	load_background(cub);
}

void	load_essential(t_cub *cub)
{
	int	i;

	load_stage_textures(cub);
	cub->game.tex = load_overlay(cub->game.path);
	if (!cub->game.tex)
		ft_error(cub, 1);
	clear_loading_bar(cub->game.tex);
	i = 0;
	while (i < 2)
	{
		cub->hands[i].tex = load_overlay(cub->hands[i].path);
		if (!cub->hands[i].tex)
			ft_error(cub, 1);
		i++;
	}
}
