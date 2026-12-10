/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/02 00:07:16 by mkimdil           #+#    #+#             */
/*   Updated: 2025/03/02 00:07:18 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	draw_filled_circle(t_minimap *minimap, float radius, uint32_t color)
{
	int			y;
	int			x;
	t_vect_int	c;

	y = -radius;
	while (y <= radius)
	{
		x = -radius;
		while (x <= radius)
		{
			if (x * x + y * y <= radius * radius)
			{
				c.x = minimap->center.x + x;
				c.y = minimap->center.y + y;
				if (c.x >= 0 && c.x < (int)minimap->img->width
					&& c.y >= 0 && c.y < (int)minimap->img->height)
					mlx_put_pixel(minimap->img, c.x, c.y, color);
			}
			x++;
		}
		y++;
	}
}

void	draw_tile(t_cub *cub, float x, float y, uint32_t color)
{
	t_vect_int	start;
	t_vect_int	pixel;
	int			i;
	int			j;

	i = 0;
	start.x = (int)(x * cub->minimap.tile_size);
	start.y = (int)(y * cub->minimap.tile_size);
	while (i < (int)cub->minimap.tile_size)
	{
		j = 0;
		while (j < (int)cub->minimap.tile_size)
		{
			pixel.x = start.x + i;
			pixel.y = start.y + j;
			draw_tile_helper(cub, pixel, color);
			j++;
		}
		i++;
	}
}

void	draw_tiles(t_cub *cub, t_vector pos)
{
	int			y;
	int			x;

	y = (int)(pos.y - cub->minimap.radar_radius);
	while (y <= (int)(pos.y + cub->minimap.radar_radius))
	{
		x = (int)(pos.x - cub->minimap.radar_radius);
		while (x <= (int)(pos.x + cub->minimap.radar_radius))
		{
			if (y >= 0 && y < cub->map.height && x >= 0
				&& x < ft_strlen(cub->map.map[y]))
				tile_helper(cub, x, y);
			x++;
		}
		y++;
	}
}

void	draw_minimap(t_cub *cub)
{
	t_vector	pos;

	pos.x = cub->player.pos.x;
	pos.y = cub->player.pos.y;
	draw_filled_circle(&cub->minimap, cub->minimap.radius, 0x222222B4);
	cub->minimap.offset.x = cub->minimap.center.x
		/ cub->minimap.tile_size - pos.x;
	cub->minimap.offset.y = cub->minimap.center.y
		/ cub->minimap.tile_size - pos.y;
	draw_tiles(cub, pos);
	draw_minimap_entities(cub);
	draw_filled_circle(&cub->minimap, 3, 0x800080FF);
	mlx_put_pixel(cub->minimap.img, cub->minimap.center.x
		+ cub->player.dir.x * 8,
		cub->minimap.center.y + cub->player.dir.y * 8, 0x800080FF);
	draw_circle_border(cub, BLACK);
}
