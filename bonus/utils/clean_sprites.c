/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_sprites.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:04:46 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:16:49 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	clean_game(t_cub *cub)
{
	pthread_mutex_destroy(&cub->game.load_mutex);
	ft_free((void **)&cub->game.path);
	if (cub->game.tex)
		mlx_delete_texture(cub->game.tex);
}

void	clean_reload(t_cub *cub)
{
	int	i;

	i = 0;
	while (i < cub->reload.num_of_frames)
	{
		ft_free((void **)&cub->reload.path[i]);
		if (cub->reload.frames[i])
			mlx_delete_texture(cub->reload.frames[i]);
		i++;
	}
}

void	clean_move(t_cub *cub)
{
	int	i;
	int	j;

	i = 0;
	while (i < 2)
	{
		j = 0;
		while (j < cub->move[i].num_of_frames)
		{
			ft_free((void **)&cub->move[i].path[j]);
			if (cub->move[i].frames[j])
				mlx_delete_texture(cub->move[i].frames[j]);
			j++;
		}
		i++;
	}
}

void	clean_weapons(t_cub *cub)
{
	int	i;
	int	j;

	i = 0;
	while (i < 2)
	{
		j = 0;
		while (j < cub->weapon[i].num_of_frames)
		{
			ft_free((void **)&cub->weapon[i].path[j]);
			if (cub->weapon[i].frames[j])
				mlx_delete_texture(cub->weapon[i].frames[j]);
			j++;
		}
		i++;
	}
}

void	clean_sprites(t_cub *cub)
{
	int	i;

	i = 0;
	while (i < 2)
	{
		ft_free((void **)&cub->hands[i].path);
		if (cub->hands[i].tex)
			mlx_delete_texture(cub->hands[i].tex);
		i++;
	}
	clean_weapons(cub);
	clean_move(cub);
	clean_reload(cub);
	clean_game(cub);
}
