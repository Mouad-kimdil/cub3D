/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_helper.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 23:00:25 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/23 04:06:17 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	draw_tile_helper(t_cub *cub, t_vect_int pixel, uint32_t color)
{
	t_vector	dt;
	float		distance;

	dt.x = pixel.x - cub->minimap.center.x;
	dt.y = pixel.y - cub->minimap.center.y;
	distance = sqrtf(dt.x * dt.x + dt.y * dt.y);
	if (distance <= cub->minimap.radius)
	{
		if (pixel.x >= 0 && pixel.x < (int)cub->minimap.img->width
			&& pixel.y >= 0 && pixel.y < (int)cub->minimap.img->height)
		{
			mlx_put_pixel(cub->minimap.img, pixel.x, pixel.y, color);
		}
	}
}

void	tile_helper(t_cub *cub, int x, int y)
{
	uint32_t	color;

	t_doors		*secret;

	color = 0x000000;
	if (cub->map.map[y][x] == 'H')
	{
		secret = find_door(cub->doors, x, y);
		color = BLUE;
		if (secret && secret->found)
			color = BROWN;
	}
	else if (cub->map.map[y][x] == '1')
		color = BLUE;
	else if (cub->map.map[y][x] == '0')
		color = WHITE;
	else if (cub->map.map[y][x] == 'P')
		color = BROWN;
	else if (cub->map.map[y][x] == 'F')
		color = GREEN;
	if (color != 0x000000)
	{
		draw_tile(cub, x + cub->minimap.offset.x,
			y + cub->minimap.offset.y, color);
	}
}

void	draw_border_helper(t_cub *cub, uint32_t color, int x, int y)
{
	t_vect_int	c;
	float		d;

	d = x * x + y * y;
	if (d <= cub->minimap.radius * cub->minimap.radius
		&& d >= (cub->minimap.radius - 2) * (cub->minimap.radius - 2))
	{
		c.x = cub->minimap.center.x + x;
		c.y = cub->minimap.center.y + y;
		if (c.x >= 0 && c.x < (int)cub->minimap.img->width
			&& c.y >= 0 && c.y < (int)cub->minimap.img->height)
			mlx_put_pixel(cub->minimap.img, c.x, c.y, color);
	}
}

void	draw_circle_border(t_cub *cub, uint32_t color)
{
	int			y;
	int			x;

	y = -cub->minimap.radius;
	while (y <= cub->minimap.radius)
	{
		x = -cub->minimap.radius;
		while (x <= cub->minimap.radius)
		{
			draw_border_helper(cub, color, x, y);
			x++;
		}
		y++;
	}
}
