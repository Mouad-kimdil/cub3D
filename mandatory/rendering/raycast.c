/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/31 16:40:51 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/24 20:42:11 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D.h"

void	prep_dda(t_cub *cub)
{
	cub->raycast.hit = 0;
	if (cub->raycast.ray_dir.x < 0)
	{
		cub->raycast.step.x = -1;
		cub->raycast.side_dist.x = (cub->player.pos.x - cub->raycast.map_pos.x)
			* cub->raycast.delta_dist.x;
	}
	else
	{
		cub->raycast.step.x = 1;
		cub->raycast.side_dist.x = (cub->raycast.map_pos.x + 1.0
				- cub->player.pos.x) * cub->raycast.delta_dist.x;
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
		cub->raycast.side_dist.y = (cub->raycast.map_pos.y + 1.0
				- cub->player.pos.y) * cub->raycast.delta_dist.y;
	}
}

void	dda_perform(t_cub *cub)
{
	while (!cub->raycast.hit)
	{
		if (cub->raycast.side_dist.x < cub->raycast.side_dist.y)
		{
			cub->raycast.side_dist.x += cub->raycast.delta_dist.x;
			cub->raycast.map_pos.x += cub->raycast.step.x;
			cub->raycast.side = HIT_VER;
		}
		else
		{
			cub->raycast.side_dist.y += cub->raycast.delta_dist.y;
			cub->raycast.map_pos.y += cub->raycast.step.y;
			cub->raycast.side = HIT_HOR;
		}
		if (cub->map.map[cub->raycast.map_pos.y][cub->raycast.map_pos.x] == '1')
			cub->raycast.hit = 1;
	}
}

void	line_calc(t_cub *cub)
{
	if (cub->raycast.side == HIT_VER)
		cub->raycast.perp_wall_dist = (cub->raycast.map_pos.x
				- cub->player.pos.x + (1 - cub->raycast.step.x) / 2)
			/ cub->raycast.ray_dir.x;
	else
		cub->raycast.perp_wall_dist = (cub->raycast.map_pos.y
				- cub->player.pos.y + (1 - cub->raycast.step.y) / 2)
			/ cub->raycast.ray_dir.y;
	cub->raycast.line_height = (int)(HEIGHT / cub->raycast.perp_wall_dist);
	cub->raycast.draw_start = -cub->raycast.line_height / 2 + HEIGHT / 2;
	if (cub->raycast.draw_start < 0)
		cub->raycast.draw_start = 0;
	cub->raycast.draw_end = cub->raycast.line_height / 2 + HEIGHT / 2;
	if (cub->raycast.draw_end >= HEIGHT)
		cub->raycast.draw_end = HEIGHT - 1;
}

void	ceil_color(t_cub *cub, int ray)
{
	int	i;

	i = 0;
	while (i < cub->raycast.draw_start)
	{
		mlx_put_pixel(cub->img, ray, i, cub->ceil_color);
		i++;
	}
	i = cub->raycast.draw_end;
	while (i < HEIGHT)
	{
		mlx_put_pixel(cub->img, ray, i, cub->floor_color);
		i++;
	}
}

void	raycast(t_cub *cub)
{
	int	ray;	

	ray = 0;
	while (ray < WIDTH)
	{
		raycast_calc(cub, ray);
		prep_dda(cub);
		dda_perform(cub);
		line_calc(cub);
		mapping_prep(cub);
		texture_mapping(cub, ray);
		ceil_color(cub, ray);
		ray++;
	}
}
