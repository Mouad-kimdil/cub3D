/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_sprites.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:03:22 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:20:03 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	load_weapon(t_cub *cub, int i)
{
	int	j;

	j = 0;
	while (j < cub->weapon[i].num_of_frames)
	{
		cub->weapon[i].frames[j] = mlx_load_png(cub->weapon[i].path[j]);
		if (!cub->weapon[i].frames[j])
			ft_error(cub, 0);
		j++;
	}
	cub->weapon[i].tex = cub->weapon[i].frames[0];
}

void	load_move(t_cub *cub, int i)
{
	int	j;

	j = 0;
	while (j < cub->move[i].num_of_frames)
	{
		cub->move[i].frames[j] = mlx_load_png(cub->move[i].path[j]);
		if (!cub->move[i].frames[j])
			ft_error(cub, 0);
		j++;
	}
	cub->move[i].tex = cub->move[i].frames[0];
}

void	load_reload(t_cub *cub)
{
	int	i;

	i = 0;
	while (i < cub->reload.num_of_frames)
	{
		cub->reload.frames[i] = mlx_load_png(cub->reload.path[i]);
		if (!cub->reload.frames[i])
			ft_error(cub, 0);
		i++;
	}
	cub->reload.tex = cub->reload.frames[0];
}

void	load_shot(t_cub *cub)
{
	int	i;
	int	j;

	i = 0;
	while (i < 2)
	{
		j = 0;
		while (j < cub->shot[i].num_of_frames)
		{
			cub->shot[i].frames[j] = mlx_load_png(cub->shot[i].path[j]);
			if (!cub->shot[i].frames[j])
				ft_error(cub, 1);
			j++;
		}
		cub->shot[i].tex = cub->shot[i].frames[0];
		i++;
	}
}
