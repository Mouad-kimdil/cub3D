/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/31 16:40:51 by mkimdil           #+#    #+#             */
/*   Updated: 2025/01/31 17:45:31 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "../../includes/cub3D.h"

void	prep_dda(t_cub *cub)
{
	cub->raycast.hit = 0;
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

void	raycast_calc(t_cub *cub, int ray)
{
	cub->raycast.camera_x = 2 * ray / (float)WIDTH - 1;
	cub->raycast.ray_dir.x = cub->player.dir.x + cub->player.plan.x * cub->raycast.camera_x;
	cub->raycast.ray_dir.y = cub->player.dir.y + cub->player.plan.y * cub->raycast.camera_x;
	cub->raycast.map_pos.x = (int)cub->player.pos.x;
	cub->raycast.map_pos.y = (int)cub->player.pos.y;
	cub->raycast.delta_dist.x = fabs(1 / cub->raycast.ray_dir.x);//sqrt(1 + (cub->raycast.ray_dir.y * cub->raycast.ray_dir.y) / (cub->raycast.ray_dir.x * cub->raycast.ray_dir.x));
	cub->raycast.delta_dist.y = fabs(1 / cub->raycast.ray_dir.y);//sqrt(1 + (cub->raycast.ray_dir.x * cub->raycast.ray_dir.x) / (cub->raycast.ray_dir.y * cub->raycast.ray_dir.y));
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
		cub->raycast.perp_wall_dist = (cub->raycast.map_pos.x - cub->player.pos.x + (1 - cub->raycast.step.x) / 2) / cub->raycast.ray_dir.x;
	else
		cub->raycast.perp_wall_dist = (cub->raycast.map_pos.y - cub->player.pos.y + (1 - cub->raycast.step.y) / 2) / cub->raycast.ray_dir.y;
	cub->raycast.line_height = (int)(HEIGHT / cub->raycast.perp_wall_dist);
	cub->raycast.draw_start = -cub->raycast.line_height / 2 + HEIGHT / 2;
	if (cub->raycast.draw_start < 0)
		cub->raycast.draw_start = 0;
	cub->raycast.draw_end = cub->raycast.line_height / 2 + HEIGHT / 2;
	if (cub->raycast.draw_end >= HEIGHT)
		cub->raycast.draw_end = HEIGHT - 1;
}

void	mapping_prep_help(t_cub *cub, double wx)
{
	 cub->raycast.tx = (wx * cub->raycast.target_texture->width);
	if (cub->raycast.side == HIT_VER && cub->raycast.ray_dir.x > 0)
		cub->raycast.tx = cub->raycast.target_texture->width - cub->raycast.tx - 1;
	if (cub->raycast.side == HIT_HOR && cub->raycast.ray_dir.y < 0)
		cub->raycast.tx = cub->raycast.target_texture->width - cub->raycast.tx - 1;
}

void	mapping_prep(t_cub *cub)
{
	double	wx;

	if (cub->raycast.side == HIT_VER)
		wx  = cub->player.pos.y + (cub->raycast.perp_wall_dist * cub->raycast.ray_dir.y);
	else
		wx = cub->player.pos.x + (cub->raycast.perp_wall_dist * cub->raycast.ray_dir.x);
	wx -= floor(wx);
	if (cub->raycast.side == HIT_VER)
	{
		if (cub->raycast.ray_dir.x > 0)
			cub->raycast.target_texture = cub->textures.east.png_texture;
		else
			cub->raycast.target_texture = cub->textures.west.png_texture;
	}
	else
	{
		if (cub->raycast.ray_dir.y > 0)
			cub->raycast.target_texture = cub->textures.south.png_texture;
		else
			cub->raycast.target_texture = cub->textures.north.png_texture;
	}
	mapping_prep_help(cub, wx);
}

void texture_mapping(t_cub *cub, int ray)
{
	int		y;
	uint8_t *pixel;
	uint32_t color;

	double step = 1.0 * cub->raycast.target_texture->height / cub->raycast.line_height;
	double tex_pos = (cub->raycast.draw_start - HEIGHT / 2 + cub->raycast.line_height / 2) * step;
	y = cub->raycast.draw_start;
	while (y < cub->raycast.draw_end)
	{
		long tex_y = (int)tex_pos % cub->raycast.target_texture->height;
		if (tex_y < 0)
			tex_y += cub->raycast.target_texture->height;

		tex_pos += step;
		if (cub->raycast.tx >= 0 && cub->raycast.tx < (long)cub->raycast.target_texture->width && tex_y >= 0 && tex_y < (long)cub->raycast.target_texture->height)
		{
			pixel = &cub->raycast.target_texture->pixels[(tex_y * cub->raycast.target_texture->width + cub->raycast.tx) * 4];
			color = (pixel[0] << 24) | (pixel[1] << 16) | (pixel[2] << 8) | pixel[3];
			mlx_put_pixel(cub->img, ray, y, color);
		}
		y++;
	}
}

void ceil_color(t_cub *cub, int ray)
{
	for (int i = 0; i < cub->raycast.draw_start; i++)
	{
		mlx_put_pixel(cub->img, ray, i, cub->ceil_color);
	}
	for (int i = cub->raycast.draw_end; i < HEIGHT; i++)
	{
		mlx_put_pixel(cub->img, ray, i, cub->floor_color);
	}
}

void    raycast(t_cub *cub)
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