/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/14 11:13:41 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/23 20:50:21 by hel-asli         ###   ########.fr       */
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

void	tex_helper(t_cub *cub, t_door_ray *ray, t_doors *door, t_tex_door *tex)
{
	long		tex_y;
	int			y;
	uint8_t		*pixel;
	uint32_t	color;

	y = tex->draw_start;
	while (y < tex->draw_end)
	{
		tex_y = (long)tex->tex_pos % tex->t->height;
		if (tex_y < 0)
			tex_y += tex->t->height;
		tex->tex_pos += tex->step;
		if (tex->tx >= 0 && tex->tx < (long)tex->t->width && tex_y >= 0
			&& tex_y < (long)tex->t->height)
		{
			pixel = &tex->t->pixels[(tex_y * tex->t->width + tex->tx) * 4];
			color = get_color_fog(pixel, door->distance);
			if (color != 255)
				mlx_put_pixel(cub->img, ray->ray, y, color);
		}
		y++;
	}
}

void	door_text(t_cub *cub, t_door_ray *ray, t_doors *door)
{
	t_tex_door	tex;

	if (ray->prep_dist <= 0.1)
		ray->prep_dist = 0.1;
	if (door->state == OPEN && ray->prep_dist <= 0.9)
		return ;
	tex.line_height = (int)(HEIGHT / ray->prep_dist);
	tex.draw_start = HEIGHT / 2 - tex.line_height / 2;
	if (tex.draw_start < 0)
		tex.draw_start = 0;
	tex.draw_end = tex.draw_start + (tex.line_height * door->height);
	if (tex.draw_end >= HEIGHT)
		tex.draw_end = HEIGHT - 1;
	if (ray->side == 0)
		tex.wx = cub->player.pos.y + (ray->prep_dist * ray->ray_dir.y);
	else
		tex.wx = cub->player.pos.x + (ray->prep_dist * ray->ray_dir.x);
	tex.wx -= floor(tex.wx);
	tex.t = door->door;
	tex.tx = (tex.wx * tex.t->width);
	if (ray->side == 0 && ray->ray_dir.x > 0)
		tex.tx = tex.t->width - tex.tx - 1;
	if (ray->side == 1 && ray->ray_dir.y < 0)
		tex.tx = tex.t->width - tex.tx - 1;
	tex.step = 1.0 * tex.t->height / tex.line_height;
	tex.tex_pos = (tex.draw_start - (HEIGHT / 2.0
				- tex.line_height / 2.0)) * tex.step;
	if (door->state == OPENING || door->state == CLOSING)
		tex.tex_pos = (tex.draw_start - tex.draw_end) * tex.step;
	tex_helper(cub, ray, door, &tex);
}

void door_t(t_cub *cub, t_door_ray *ray, t_doors *door)
{
	t_tex_door	tex;

	tex.line_height = (int)(HEIGHT / ray->prep_dist);
	tex.draw_start = HEIGHT / 2 - tex.line_height / 2;
	if (tex.draw_start < 0)
		tex.draw_start = 0;
	tex.draw_end = tex.line_height / 2 + HEIGHT / 2;
	if (tex.draw_end >= HEIGHT)
		tex.draw_end = HEIGHT - 1;
	if (ray->side == 0)
		tex.wx = cub->player.pos.y + (ray->prep_dist * ray->ray_dir.y);
	else
		tex.wx = cub->player.pos.x + (ray->prep_dist * ray->ray_dir.x);
	tex.wx -= floor(tex.wx);
	tex.t = door->door;
	tex.tx = (tex.wx * tex.t->width);
	if (ray->side == 0 && ray->ray_dir.x > 0)
		tex.tx = tex.t->width - tex.tx - 1;
	if (ray->side == 1 && ray->ray_dir.y < 0)
		tex.tx = tex.t->width - tex.tx - 1;
	tex.step = 1.0 * tex.t->height / tex.line_height;
	tex.tex_pos = (tex.draw_start - HEIGHT / 2.0
			+ tex.line_height / 2.0) * tex.step;
	tex_helper(cub, ray, door, &tex);
}
