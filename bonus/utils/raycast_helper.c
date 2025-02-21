/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_helper.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:49:31 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:50:17 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	calc_sprite(t_cub *cub)
{
	t_doors	*tmp;

	tmp = cub->doors;
	while (tmp)
	{
		if (tmp->pos.x == cub->raycast.map_pos.x
			&& tmp->pos.y == cub->raycast.map_pos.y)
		{
			tmp->sprite.x = cub->raycast.map_pos.x + 0.5;
			tmp->sprite.y = cub->raycast.map_pos.y + 0.5;
			tmp->sprite.pos.x = cub->raycast.map_pos.x;
			tmp->sprite.pos.y = cub->raycast.map_pos.y;
			tmp->distance = sqrt(
					(cub->player.pos.x - tmp->sprite.pos.x)
					* (cub->player.pos.x - tmp->sprite.pos.x)
					+ (cub->player.pos.y - tmp->sprite.pos.y)
					* (cub->player.pos.y - tmp->sprite.pos.y)
					);
			tmp->sprite.distance = tmp->distance;
			break ;
		}
		tmp = tmp->next;
	}
}

void	move_dda(t_cub *cub)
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
}

void	dda_perform(t_cub *cub, int ray)
{
	while (!cub->raycast.hit)
	{
		move_dda(cub);
		if (cub->map.map[cub->raycast.map_pos.y][cub->raycast.map_pos.x] == '1')
			cub->raycast.hit = 1;
		if (cub->map.map[cub->raycast.map_pos.y][cub->raycast.map_pos.x] == 'P'
		|| cub->map.map[cub->raycast.map_pos.y][cub->raycast.map_pos.x] == 'H')
			add_door_ray(cub, ray);
		if (cub->map.map[cub->raycast.map_pos.y][cub->raycast.map_pos.x] == 'F')
			calc_sprite(cub);
	}
	if (cub->raycast.side == HIT_VER)
		cub->raycast.perp_wall_dist = (cub->raycast.map_pos.x
				- cub->player.pos.x + (1 - cub->raycast.step.x)
				/ 2.0) / cub->raycast.ray_dir.x;
	else
		cub->raycast.perp_wall_dist = (cub->raycast.map_pos.y
				- cub->player.pos.y + (1 - cub->raycast.step.y)
				/ 2.0) / cub->raycast.ray_dir.y;
}

void	pre_wall_tex(t_cub *cub)
{
	cub->raycast.line_height = (int)(HEIGHT / cub->raycast.perp_wall_dist);
	cub->raycast.draw_start = HEIGHT / 2 - cub->raycast.line_height / 2;
	if (cub->raycast.draw_start < 0)
		cub->raycast.draw_start = 0;
	cub->raycast.draw_end = cub->raycast.draw_start + cub->raycast.line_height;
	if (cub->raycast.draw_end >= HEIGHT)
		cub->raycast.draw_end = HEIGHT - 1;
	if (cub->raycast.side == HIT_VER)
		cub->raycast.wall_x = cub->player.pos.y
			+ (cub->raycast.perp_wall_dist * cub->raycast.ray_dir.y);
	else
		cub->raycast.wall_x = cub->player.pos.x
			+ (cub->raycast.perp_wall_dist * cub->raycast.ray_dir.x);
	cub->raycast.wall_x -= floor(cub->raycast.wall_x);
	cub->raycast.texture = chose_texture(cub);
	cub->raycast.tx = (cub->raycast.wall_x * cub->raycast.texture->width);
	if (cub->raycast.side == HIT_VER && cub->raycast.ray_dir.x > 0)
		cub->raycast.tx = cub->raycast.texture->width - cub->raycast.tx - 1;
	if (cub->raycast.side == HIT_HOR && cub->raycast.ray_dir.y < 0)
		cub->raycast.tx = cub->raycast.texture->width - cub->raycast.tx - 1;
	cub->raycast.offset = 1.0 * cub->raycast.texture->height
		/ cub->raycast.line_height;
	cub->raycast.tex_pos = (cub->raycast.draw_start - HEIGHT
			/ 2.0 + cub->raycast.line_height / 2.0) * cub->raycast.offset;
}

void	walls_tex(t_cub *cub, int ray)
{
	int			y;
	long		tex_y;
	uint8_t		*pixel;
	uint32_t	color;

	y = cub->raycast.draw_start;
	while (y < cub->raycast.draw_end)
	{
		tex_y = fmodf(cub->raycast.tex_pos, cub->raycast.texture->height);
		if (tex_y < 0)
			tex_y += cub->raycast.texture->height;
		cub->raycast.tex_pos += cub->raycast.offset;
		if (cub->raycast.tx >= 0 && cub->raycast.tx
			< (long)cub->raycast.texture->width && tex_y >= 0
			&& tex_y < (long)cub->raycast.texture->height)
		{
			pixel = &cub->raycast.texture->pixels[(tex_y
					* cub->raycast.texture->width + cub->raycast.tx) * 4];
			color = get_color_fog(pixel, cub->raycast.perp_wall_dist);
			mlx_put_pixel(cub->img, ray, y, color);
		}
		y++;
	}
}
