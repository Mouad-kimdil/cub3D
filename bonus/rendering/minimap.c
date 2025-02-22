/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 15:22:50 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/22 16:06:31 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	draw_filled_circle(mlx_image_t *image, int center_x, int center_y,
		int radius, uint32_t color)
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

void draw_tile(mlx_image_t *image, float x, float y, float tile_size, uint32_t color, 
		float center_x, float center_y, float max_radius)
{
	int start_x = (int)(x * tile_size);
	int start_y = (int)(y * tile_size);

	for (int i = 0; i < (int)tile_size; i++)
	{
		for (int j = 0; j < (int)tile_size; j++)
		{
			int pixel_x = start_x + i;
			int pixel_y = start_y + j;

			// Calculate distance from center of minimap
			float dx = pixel_x - center_x;
			float dy = pixel_y - center_y;
			float distance = sqrtf(dx * dx + dy * dy);

			if (distance <= max_radius)
			{
				if (pixel_x >= 0 && pixel_x < (int)image->width && 
						pixel_y >= 0 && pixel_y < (int)image->height)
				{
					mlx_put_pixel(image, pixel_x, pixel_y, color);
				}
			}
		}
	}
}

void draw_minimap(t_cub *cub)
{
	cub->mmap.radius = cub->minimap->width / 2.0;
	cub->mmap.tile_size =  8;   // Size of each tile
	cub->mmap.radar_radius = cub->mmap.radius / cub->mmap.tile_size;

	cub->mmap.center.x = cub->minimap->width / 2.0;
	cub->mmap.center.y = cub->minimap->height / 2.0;

	// ft_memset(cub->minimap->pixels, 0, sizeof(uint32_t) * (cub->minimap->width * cub->minimap->height));
	// ft_memset(cub->minimap->pixels, 0, cub->minimap->width * cub->minimap->height * sizeof(uint32_t));

	float player_x = cub->player.pos.x;
	float player_y = cub->player.pos.y;
	draw_filled_circle(cub->minimap, cub->mmap.center.x, cub->mmap.center.y, cub->mmap.radius, 0x222222B4);

	float offset_x = cub->mmap.center.x / cub->mmap.tile_size - player_x;
	float offset_y = cub->mmap.center.y / cub->mmap.tile_size - player_y;

	// Draw the visible tiles
	for (int y = (int)(player_y - cub->mmap.radar_radius); y <= (int)(player_y + cub->mmap.radar_radius); y++)
	{
		for (int x = (int)(player_x - cub->mmap.radar_radius); x <= (int)(player_x + cub->mmap.radar_radius); x++)
		{
			if (y >= 0 && y < cub->map.height && x >= 0 && x < ft_strlen(cub->map.map[y]))
			{
				char tile = cub->map.map[y][x];
				uint32_t tile_color;

				if (tile == '1')
					tile_color = BLUE;
				else if (tile == '0')
					tile_color = WHITE;
				else if (tile == 'P' || tile == 'H')
					tile_color = BROWN;
				else if (tile == 'F')
					tile_color = GREEN;
				else
					continue;

				draw_tile(cub->minimap, 
						x + offset_x, 
						y + offset_y, 
						cub->mmap.tile_size, 
						tile_color,
						cub->mmap.center.x,
						cub->mmap.center.y,
						cub->mmap.radius);
			}
		}
	}
	draw_filled_circle(cub->minimap, cub->mmap.center.x, cub->mmap.center.y, 4, 0x800080FF);
	draw_circle_border(cub->minimap, cub->mmap.center.x, cub->mmap.center.y, cub->mmap.radius, BLACK);
}