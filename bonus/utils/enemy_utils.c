/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 15:30:10 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/22 15:30:26 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	cast_ray(t_cub *cub)
{
	cub->ray.camera_x = 2 * (WIDTH / 2.0) / (double)WIDTH - 1;
	cub->ray.ray_dir.x = cub->player.dir.x + cub->player.plan.x * cub->ray.camera_x;
	cub->ray.ray_dir.y = cub->player.dir.y + cub->player.plan.y * cub->ray.camera_x;
	cub->ray.map_pos.x = (int)cub->player.pos.x;
	cub->ray.map_pos.y = (int)cub->player.pos.y;
	cub->ray.delta_dist.x = fabs(1 / cub->ray.ray_dir.x);
	cub->ray.delta_dist.y = fabs(1 / cub->ray.ray_dir.y);
	if (cub->ray.ray_dir.x < 0)
	{
		cub->ray.step.x = -1;
		cub->ray.side_dist.x = (cub->player.pos.x - cub->ray.map_pos.x) * cub->ray.delta_dist.x;
	}
	else
	{
		cub->ray.step.x = 1;
		cub->ray.side_dist.x = (cub->ray.map_pos.x + 1.0 - cub->player.pos.x) * cub->ray.delta_dist.x;
	}
	if (cub->ray.ray_dir.y < 0)
	{
		cub->ray.step.y = -1;
		cub->ray.side_dist.y = (cub->player.pos.y - cub->ray.map_pos.y) * cub->ray.delta_dist.y;
	}
	else
	{
		cub->ray.step.y = 1;
		cub->ray.side_dist.y = (cub->ray.map_pos.y + 1.0 - cub->player.pos.y) * cub->ray.delta_dist.y;
	}
	cub->ray.hit = 0;
	while (!cub->ray.hit)
	{
		if (cub->ray.side_dist.x < cub->ray.side_dist.y)
		{
			cub->ray.side_dist.x += cub->ray.delta_dist.x;
			cub->ray.map_pos.x += cub->ray.step.x;
			cub->ray.side = HIT_VER;
		}
		else
		{
			cub->ray.side_dist.y += cub->ray.delta_dist.y;
			cub->ray.map_pos.y += cub->ray.step.y;
			cub->ray.side = HIT_HOR;
		}
		if (cub->map.map[cub->ray.map_pos.y][cub->ray.map_pos.x] == '1' || cub->map.map[cub->ray.map_pos.y][cub->ray.map_pos.x] == 'P' || cub->map.map[cub->ray.map_pos.y][cub->ray.map_pos.x] == 'H')
			cub->ray.hit = 1;
		if (cub->map.map[cub->ray.map_pos.y][cub->ray.map_pos.x] == 'F')
		{
			cub->ray.hit = 1;
			cub->tr = 1;
		}			
	}
}

int	get_num(t_doors *door)
{
	t_doors	*tmp = door;
	double	ds = INT32_MAX;
	int		num = -1;

	while (tmp)
	{
		if (tmp->type == SPRITE)
		{
			if (tmp->sprite.distance < ds && tmp->sprite.distance >= 0.0)
			{
				ds = tmp->sprite.distance;
				num = tmp->sprite.num;
			}
		}
		tmp = tmp->next;
	}
	return (num);
}

void	reduce_health(t_cub *cub, int num)
{
	t_doors	*tmp = cub->doors;

	while (tmp)
	{
		if (tmp->type == SPRITE && tmp->sprite.num == num && tmp->sprite.health >= 0)
		{
			tmp->sprite.health--;
			if (tmp->sprite.health == 0)
			{
				cub->map.map[(int)tmp->sprite.y][(int)tmp->sprite.x] = '0';
				tmp->sprite.health--;
			}
		}
		tmp = tmp->next;
	}
}
