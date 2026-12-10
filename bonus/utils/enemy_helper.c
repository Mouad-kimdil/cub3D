/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_helper.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 23:46:26 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/23 23:51:50 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	cast_ray_pre(t_cub *cub)
{
	cub->ray.camera_x = 2 * (WIDTH / 2.0) / (double)WIDTH - 1;
	cub->ray.ray_dir.x = cub->player.dir.x + cub->player.plan.x
		* cub->ray.camera_x;
	cub->ray.ray_dir.y = cub->player.dir.y + cub->player.plan.y
		* cub->ray.camera_x;
	cub->ray.map_pos.x = (int)cub->player.pos.x;
	cub->ray.map_pos.y = (int)cub->player.pos.y;
	cub->ray.delta_dist.x = fabs(1 / cub->ray.ray_dir.x);
	cub->ray.delta_dist.y = fabs(1 / cub->ray.ray_dir.y);
}

void	cast_ray_calc(t_cub *cub)
{
	cast_ray_pre(cub);
	if (cub->ray.ray_dir.x < 0)
	{
		cub->ray.step.x = -1;
		cub->ray.side_dist.x = (cub->player.pos.x - cub->ray.map_pos.x)
			* cub->ray.delta_dist.x;
	}
	else
	{
		cub->ray.step.x = 1;
		cub->ray.side_dist.x = (cub->ray.map_pos.x + 1.0 - cub->player.pos.x)
			* cub->ray.delta_dist.x;
	}
	if (cub->ray.ray_dir.y < 0)
	{
		cub->ray.step.y = -1;
		cub->ray.side_dist.y = (cub->player.pos.y - cub->ray.map_pos.y)
			* cub->ray.delta_dist.y;
	}
	else
	{
		cub->ray.step.y = 1;
		cub->ray.side_dist.y = (cub->ray.map_pos.y + 1.0 - cub->player.pos.y)
			* cub->ray.delta_dist.y;
	}
}

void	step_shot_ray(t_cub *cub)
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
}
