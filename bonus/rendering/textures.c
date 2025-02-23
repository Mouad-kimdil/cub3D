/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/14 11:13:41 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/23 01:49:22 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	floor_texture(t_cub *cub, int ray, int y)
{
	t_vector		fc_cord;
	t_vect_int		tex_cord;
	mlx_texture_t	*tex;
	uint8_t			*pixel;
	float			dt;

	tex = cub->textures.ceil.png_texture;
	while (y < HEIGHT - 1)
	{
		dt = HEIGHT / (2.0 * y - HEIGHT);
		fc_cord.x = cub->player.pos.x + dt * cub->raycast.ray_dir.x;
		fc_cord.y = cub->player.pos.y + dt * cub->raycast.ray_dir.y;
		tex_cord.x = (int)(fc_cord.x * tex->width) % tex->width;
		tex_cord.y = (int)(fc_cord.y * tex->height) % tex->height;
		if (tex_cord.x >= 0 && tex_cord.x < (long)tex->width
			&& tex_cord.y >= 0 && (long)tex_cord.y < tex->height)
		{
			pixel = &tex->pixels[(tex_cord.y * tex->width + tex_cord.x) * 4];
			mlx_put_pixel(cub->img, ray, y, get_color_fog(pixel, dt));
		}
		y++;
	}
}

void	ceil_texture(t_cub *cub, int ray, int y)
{
	t_vector		fc_cord;
	t_vect_int		tex_cord;
	mlx_texture_t	*tex;
	uint8_t			*pixel;
	float			dt;

	tex = cub->textures.floor.png_texture;
	while (y < cub->raycast.draw_start)
	{
		dt = HEIGHT / (HEIGHT - 2.0 * y);
		fc_cord.x = cub->player.pos.x + dt * cub->raycast.ray_dir.x;
		fc_cord.y = cub->player.pos.y + dt * cub->raycast.ray_dir.y;
		tex_cord.x = (int)(fc_cord.x * tex->width) % tex->width;
		tex_cord.y = (int)(fc_cord.y * tex->height) % tex->height;
		if (tex_cord.x >= 0 && tex_cord.x < (long)tex->width
			&& tex_cord.y >= 0 && (long)tex_cord.y < tex->height)
		{
			pixel = &tex->pixels[(tex_cord.y * tex->width + tex_cord.x) * 4];
			mlx_put_pixel(cub->img, ray, y, get_color_fog(pixel, dt));
		}
		y++;
	}
}

void door_text(t_cub *cub, t_door_ray *ray, t_doors *door)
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
	// double tex_pos = ((draw_start - draw_end) * step);
	double tex_pos = (draw_start - (HEIGHT / 2 -line_height / 2)) * step;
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
			mlx_put_pixel(cub->img, ray->ray, y, color);
		}
		y++;
	}
}

void door_t(t_cub *cub, t_door_ray *ray, t_doors *door)
{
	int	y;
	
	// if (door->state == OPEN && ray->prep_dist <= 0.9)
	// 	return ;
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
	// double tex_pos = ((draw_start - draw_end) * step);
	double tex_pos = (draw_start - HEIGHT / 2 + line_height / 2) * step;
	// if (door->state == OPENING || door->state == CLOSING)
	// 	tex_pos = (draw_start - draw_end) * step;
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
			uint32_t color = (pixel[0] << 24) | (pixel[1] << 16) | (pixel[2] << 8) | pixel[3];
			if (color != 255)
				mlx_put_pixel(cub->img, ray->ray, y, color);
		}
		y++;
	}
}