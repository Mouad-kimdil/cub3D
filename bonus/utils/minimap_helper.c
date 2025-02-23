/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_helper.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 23:00:25 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/23 01:08:27 by hel-asli         ###   ########.fr       */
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
			mlx_put_pixel(cub->minimap.img, cub->minimap.center.x,
				cub->minimap.center.y, color);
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

void	door_text(t_cub *cub, t_door_ray *ray, t_doors *door)
{
	int	y;

	if (ray->prep_dist <= 0.1)
		ray->prep_dist = 0.1;
	if (door->state == OPEN && ray->prep_dist <= 0.9)
		return ;
	int line_height = (int)(HEIGHT / ray->prep_dist);
	int draw_start = HEIGHT / 2 - line_height / 2;
	if (draw_start < 0)
		draw_start = 0;
	int draw_end = draw_start + (line_height * door->height);
	if (draw_end >= HEIGHT)
		draw_end = HEIGHT - 1;
	double wx;
	if (ray->side == 0)
		wx = cub->player.pos.y + (ray->prep_dist * ray->ray_dir.y);
	else
		wx = cub->player.pos.x + (ray->prep_dist * ray->ray_dir.x);
	wx -= floor(wx);
	mlx_texture_t *t = door->door;
	long tx = (wx * t->width);
	if (ray->side == 0 && ray->ray_dir.x > 0)
		tx = t->width - tx - 1;
	if (ray->side == 1 && ray->ray_dir.y < 0)
		tx = t->width - tx - 1;
	double step = 1.0 * t->height / line_height;
	double tex_pos = (draw_start - (HEIGHT / 2.0 -line_height / 2.0)) * step;
	if (door->state == OPENING || door->state == CLOSING)
		tex_pos = (draw_start - draw_end) * step;
	y = draw_start;
	while (y < draw_end)
	{
		long tex_y = (long)tex_pos % t->height;
		if (tex_y < 0)
			tex_y += t->height;
		tex_pos += step;
		if (tx >= 0 && tx < (long)t->width && tex_y >= 0 && tex_y < (long)t->height)
		{
			uint8_t *pixel = &t->pixels[(tex_y * t->width + tx) * 4];
			uint32_t color = get_color_fog(pixel, ray->prep_dist);
			if (color != 255)
				mlx_put_pixel(cub->img, ray->ray, y, color);
		}
		y++;
	}
}

void door_t(t_cub *cub, t_door_ray *ray, t_doors *door)
{
	int	y;

	int line_height = (int)(HEIGHT / ray->prep_dist);
	int draw_start = HEIGHT / 2 - line_height / 2;;
	if (draw_start < 0)
		draw_start = 0;
	int draw_end = line_height / 2 + HEIGHT / 2;
	if (draw_end >= HEIGHT)
		draw_end = HEIGHT - 1;
	double wx;
	if (ray->side == 0)
		wx = cub->player.pos.y + (ray->prep_dist * ray->ray_dir.y);
	else
		wx = cub->player.pos.x + (ray->prep_dist * ray->ray_dir.x);
	wx -= floor(wx);
	mlx_texture_t *t = door->door;
	long tx = (wx * t->width);
	if (ray->side == 0 && ray->ray_dir.x > 0)
		tx = t->width - tx - 1;
	if (ray->side == 1 && ray->ray_dir.y < 0)
		tx = t->width - tx - 1;
	double step = 1.0 * t->height / line_height;
	double tex_pos = (draw_start - HEIGHT / 2.0 + line_height / 2.0) * step;
	y = draw_start;
	while (y < draw_end)
	{
		long tex_y = (long)tex_pos % t->height;
		if (tex_y < 0)
			tex_y += t->height;

		tex_pos += step;
		if (tx >= 0 && tx < (long)t->width && tex_y >= 0 && tex_y < (long)t->height)
		{
			uint8_t *pixel = &t->pixels[(tex_y * t->width + tx) * 4];
			uint32_t color = get_color_fog(pixel, door->distance);
			if (color != 255)
				mlx_put_pixel(cub->img, ray->ray, y, color);
		}
		y++;
	}
}