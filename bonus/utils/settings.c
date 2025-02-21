/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   settings.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:02:57 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:21:06 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

double	*set_val(double x1, double x2, double x3, double x4)
{
	double	*arr;

	arr = malloc(sizeof(double) * 4);
	if (!arr)
		return (NULL);
	arr[0] = x1;
	arr[1] = x2;
	arr[2] = x3;
	arr[3] = x4;
	return (arr);
}

void	set_direction(t_cub *cub)
{
	cub->direction.dir = ft_strdup("NSEW");
	cub->direction.dir_x = set_val(0, 0, 1, -1);
	cub->direction.dir_y = set_val(-1, 1, 0, 0);
	cub->direction.plane_x = set_val(0.70, -0.70, 0, 0);
	cub->direction.plane_y = set_val(0, 0, 0.70, -0.70);
	if (!cub->direction.dir || !cub->direction.dir_x
		|| !cub->direction.dir_y || !cub->direction.plane_x
		|| !cub->direction.plane_y)
		ft_exit(MALLOC_FAILURE, cub, 1);
}

void	find_player(t_cub *cub)
{
	int		x;
	int		y;
	char	dir;

	y = 0;
	cub->player.move_speed = 0.1;
	cub->player.rot_speed = 0.1;
	while (cub->map.map[y])
	{
		x = 0;
		while (cub->map.map[y][x])
		{
			dir = cub->map.map[y][x];
			if (dir == 'N' || dir == 'S' || dir == 'E' || dir == 'W')
			{
				set_player_dir(cub, dir, x, y);
				return ;
			}
			x++;
		}
		y++;
	}
}

void	set_player_dir(t_cub *cub, char dir, int x, int y)
{
	int	i;

	cub->player.pos.x = x + 0.5;
	cub->player.pos.y = y + 0.5;
	cub->map.map[y][x] = '0';
	i = 0;
	while (i < 4)
	{
		if (dir == cub->direction.dir[i])
		{
			cub->player.dir.x = cub->direction.dir_x[i];
			cub->player.dir.y = cub->direction.dir_y[i];
			cub->player.plan.x = cub->direction.plane_x[i];
			cub->player.plan.y = cub->direction.plane_y[i];
			break ;
		}
		i++;
	}
}
