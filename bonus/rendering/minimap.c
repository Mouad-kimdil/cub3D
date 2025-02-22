/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hamza <hamza@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 15:22:50 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/22 21:12:59 by hamza            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	draw_filled_circle(t_minimap *minimap, float radius,  uint32_t color)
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

void	draw_circle_border(mlx_image_t *image, int center_x, int center_y,
		int radius, uint32_t color)
{
	int			y;
	int			x;
	int			d;
	t_vect_int	c;

	y = -radius;
	while (y <= radius)
	{
		x = -radius;
		while (x <= radius)
		{
			d = x * x + y * y;
			if (d <= radius * radius && d >= (radius - 2) * (radius - 2))
			{
				c.x = center_x + x;
				c.y = center_y + y;
				if (c.x >= 0 && c.x < (int)image->width
						&& c.y >= 0 && c.y < (int)image->height)
					mlx_put_pixel(image, c.x, c.y, color);
			}
			x++;
		}
		y++;
	}
}

void draw_tile(t_cub *cub, float x, float y, uint32_t color)
{
	t_vect_int	start;
	t_vect_int	pixel;
	t_vector	dt;
	float 		distance;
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

			dt.x = pixel.x - cub->minimap.center.x;
			dt.y = pixel.y - cub->minimap.center.y;
			distance = sqrtf(dt.x * dt.x + dt.y * dt.y);

			if (distance <=  cub->minimap.radius)
			{
				if (pixel.x >= 0 && pixel.x < (int)cub->minimap.img->width && 
						pixel.y >= 0 && pixel.y < (int)cub->minimap.img->height)
				{
					mlx_put_pixel(cub->minimap.img, pixel.x, pixel.y, color);
				}
			}
			j++;
		}
		i++;
	}
}

void tile_helper(t_cub *cub , int x, int y)
{
	uint32_t color;

	color = 0x000000;
	if (cub->map.map[y][x] == '1')
		color = BLUE;
	else if (cub->map.map[y][x] == '0')
		color = WHITE;
	else if (cub->map.map[y][x] == 'P' || cub->map.map[y][x] == 'H')
		color = BROWN;
	else if (cub->map.map[y][x] == 'F')
		color = GREEN;
	
	if (color != 0x000000)
	{
		draw_tile(cub, x + cub->minimap.offset.x, 
						y + cub->minimap.offset.y, 
						color);
	}
}

void draw_tiles(t_cub *cub, t_vector pos)
{
	int			y;
	int			x;

	y =  (int)(pos.y - cub->minimap.radar_radius);
	while (y <= (int)(pos.y + cub->minimap.radar_radius))
	{
		x = (int)(pos.x - cub->minimap.radar_radius);
		while (x <= (int)(pos.x + cub->minimap.radar_radius))
		{
			if (y >= 0 && y < cub->map.height && x >= 0 && x < ft_strlen(cub->map.map[y]))
				tile_helper(cub, x, y);
			x++;
		}
		y++;
	}

}

void draw_minimap(t_cub *cub)
{
	t_vector pos;

	pos.x = cub->player.pos.x;
	pos.y = cub->player.pos.y;
	draw_filled_circle(&cub->minimap, cub->minimap.radius, 0x222222B4);
	cub->minimap.offset.x = cub->minimap.center.x / cub->minimap.tile_size - pos.x;
	cub->minimap.offset.y = cub->minimap.center.y / cub->minimap.tile_size - pos.y;
	draw_tiles(cub, pos);
	draw_filled_circle(&cub->minimap, 4, 0x800080FF);
	draw_circle_border(cub->minimap.img, cub->minimap.center.x, cub->minimap.center.y, cub->minimap.radius, BLACK);
}
