/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/12 21:07:20 by hel-asli          #+#    #+#             */
/*   Updated: 2025/01/12 21:07:22 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void raycast_calc(t_cub *cub, int ray)
{
		cub->raycast.camera_x = 2 * ray / (double)WIDTH - 1;
		cub->raycast.ray_dir.x = cub->player.dir.x + cub->player.plan.x * cub->raycast.camera_x;
		cub->raycast.ray_dir.y = cub->player.dir.y + cub->player.plan.y * cub->raycast.camera_x;
		cub->raycast.map_pos.x = (int)cub->player.pos.x;
		cub->raycast.map_pos.y = (int)cub->player.pos.y;
		cub->raycast.delta_dist.x = fabs(1 / cub->raycast.ray_dir.x);
		cub->raycast.delta_dist.y = fabs(1 / cub->raycast.ray_dir.y);
		if (cub->raycast.ray_dir.x < 0)
		{
			cub->raycast.step.x = -1;
			cub->raycast.side_dist.x = (cub->player.pos.x - cub->raycast.map_pos.x) * cub->raycast.delta_dist.x;
		}
		else
		{
			cub->raycast.step.x = 1;
			cub->raycast.side_dist.x = (cub->raycast.map_pos.x + 1.0 - cub->player.pos.x) * cub->raycast.delta_dist.x;
		}
		if (cub->raycast.ray_dir.y < 0)
		{
			cub->raycast.step.y = -1;
			cub->raycast.side_dist.y = (cub->player.pos.y - cub->raycast.map_pos.y) * cub->raycast.delta_dist.y;
		}
		else
		{
			cub->raycast.step.y = 1;
			cub->raycast.side_dist.y = (cub->raycast.map_pos.y + 1.0 - cub->player.pos.y) * cub->raycast.delta_dist.y;
		}
}

void dda_perform(t_cub *cub)
{
	cub->raycast.hit = 0;
	while (!cub->raycast.hit)
	{
		if (cub->raycast.side_dist.x < cub->raycast.side_dist.y)
		{
			cub->raycast.side_dist.x += cub->raycast.delta_dist.x;
			cub->raycast.map_pos.x += cub->raycast.step.x;
			cub->raycast.side = 0;
		}
		else
		{
			cub->raycast.side_dist.y += cub->raycast.delta_dist.y;
			cub->raycast.map_pos.y += cub->raycast.step.y;
			cub->raycast.side = 1;
		}
		if (cub->map.map[cub->raycast.map_pos.y][cub->raycast.map_pos.x] == '1')
			cub->raycast.hit = 1;
	}
	if (cub->raycast.side == 0)
		cub->raycast.perp_wall_dist = (cub->raycast.map_pos.x - cub->player.pos.x + (1 - cub->raycast.step.x) / 2) / cub->raycast.ray_dir.x;
	else
		cub->raycast.perp_wall_dist = (cub->raycast.map_pos.y - cub->player.pos.y + (1 - cub->raycast.step.y) / 2) / cub->raycast.ray_dir.y;
}


void walls_text(t_cub *cub, int ray)
{
	int	y;
	if (cub->raycast.perp_wall_dist <= 0.000001)
		cub->raycast.perp_wall_dist = 0.000001;
	cub->raycast.line_height = (int)(HEIGHT / cub->raycast.perp_wall_dist);
	cub->raycast.draw_start = HEIGHT / 2 - cub->raycast.line_height / 2;
	if (cub->raycast.draw_start < 0)
		cub->raycast.draw_start = 0;
	cub->raycast.draw_end = cub->raycast.line_height / 2 + HEIGHT / 2;
	if (cub->raycast.draw_end >= HEIGHT)
		cub->raycast.draw_end = HEIGHT - 1;
	if (cub->raycast.side == 0)
		cub->raycast.wall_x = cub->player.pos.y + (cub->raycast.perp_wall_dist * cub->raycast.ray_dir.y);
	else
		cub->raycast.wall_x = cub->player.pos.x + (cub->raycast.perp_wall_dist * cub->raycast.ray_dir.x);
	cub->raycast.wall_x -= floor(cub->raycast.wall_x);
	cub->raycast.texture = chose_texture(cub);
	long tx = (cub->raycast.wall_x * cub->raycast.texture->width);
	if (cub->raycast.side == 0 && cub->raycast.ray_dir.x > 0)
		tx = cub->raycast.texture->width - tx - 1;
	if (cub->raycast.side == 1 && cub->raycast.ray_dir.y < 0)
		tx = cub->raycast.texture->width - tx - 1;
	double step = 1.0 * cub->raycast.texture->height / cub->raycast.line_height;
	double tex_pos = (cub->raycast.draw_start - HEIGHT / 2 + cub->raycast.line_height / 2) * step;
	y = cub->raycast.draw_start;
	while (y < cub->raycast.draw_end)
	{
		long tex_y = fmodf(tex_pos, cub->raycast.texture->height);
		if (tex_y < 0)
			tex_y += cub->raycast.texture->height;

		tex_pos += step;
		if (tx >= 0 && tx < (long)cub->raycast.texture->width && tex_y >= 0 && tex_y < (long)cub->raycast.texture->height)
		{
			uint8_t *pixel = &cub->raycast.texture->pixels[(tex_y * cub->raycast.texture->width + tx) * 4];
			uint32_t color = (pixel[0] << 24) | (pixel[1] << 16) | (pixel[2] << 8) | pixel[3];
			mlx_put_pixel(cub->img, ray, y, color);
		}
		y++;
	}
}

void    raycast(t_cub *cub)
{
	int	ray;
    double wx;
    mlx_texture_t *t;

	ray = 0;
	while (ray < WIDTH)
	{
		raycast_calc(cub, ray);
		dda_perform(cub);
		walls_text(cub, ray);
		ceil_floor_text(cub, ray, 0);
		ceil_floor_text(cub, ray, 1);
		ray++;
	}
}