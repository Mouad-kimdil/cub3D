/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 01:31:36 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/23 01:34:28 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	dda_prep(t_cub *cub)
{
	if (cub->raycast.ray_dir.x < 0)
	{
		cub->raycast.step.x = -1;
		cub->raycast.side_dist.x = (cub->player.pos.x - cub->raycast.map_pos.x)
			* cub->raycast.delta_dist.x;
	}
	else
	{
		cub->raycast.step.x = 1;
		cub->raycast.side_dist.x = (cub->raycast.map_pos.x
				+ 1.0 - cub->player.pos.x) * cub->raycast.delta_dist.x;
	}
	if (cub->raycast.ray_dir.y < 0)
	{
		cub->raycast.step.y = -1;
		cub->raycast.side_dist.y = (cub->player.pos.y
				- cub->raycast.map_pos.y) * cub->raycast.delta_dist.y;
	}
	else
	{
		cub->raycast.step.y = 1;
		cub->raycast.side_dist.y = (cub->raycast.map_pos.y
				+ 1.0 - cub->player.pos.y) * cub->raycast.delta_dist.y;
	}
	cub->raycast.hit = 0;
}

void	raycast_calc(t_cub *cub, int ray)
{
	cub->raycast.camera_x = 2 * ray / (double)WIDTH - 1;
	cub->raycast.ray_dir.x = cub->player.dir.x
		+ cub->player.plan.x * cub->raycast.camera_x;
	cub->raycast.ray_dir.y = cub->player.dir.y
		+ cub->player.plan.y * cub->raycast.camera_x;
	cub->raycast.map_pos.x = (int)cub->player.pos.x;
	cub->raycast.map_pos.y = (int)cub->player.pos.y;
	cub->raycast.delta_dist.x = fabs(1 / cub->raycast.ray_dir.x);
	cub->raycast.delta_dist.y = fabs(1 / cub->raycast.ray_dir.y);
}

float	calculate_distance(t_cub *cub)
{
	float	pr;

	pr = 0;
	if (cub->raycast.side == HIT_VER)
		pr = (cub->raycast.map_pos.x - cub->player.pos.x
				+ (1 - cub->raycast.step.x) / 2.0) / cub->raycast.ray_dir.x;
	else
		pr = (cub->raycast.map_pos.y - cub->player.pos.y
				+ (1 - cub->raycast.step.y) / 2.0) / cub->raycast.ray_dir.y;
	return (pr);
}
