/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:02:24 by mkimdil           #+#    #+#             */
/*   Updated: 2025/03/02 00:07:46 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

int	fog_shade(double distance)
{
	if (distance <= 1.0)
		return (256);
	return ((int)(256.0 / distance));
}

uint32_t	fog_px(uint32_t px, int shade)
{
	uint32_t	rb;
	uint32_t	g;

	rb = ((px & 0x00FF00FF) * (uint32_t)shade >> 8) & 0x00FF00FF;
	g = ((px & 0x0000FF00) * (uint32_t)shade >> 8) & 0x0000FF00;
	return (rb | g | (px & 0xFF000000));
}

uint32_t	tint_px(uint32_t px, int shade, int red, int white)
{
	uint32_t	r;
	uint32_t	g;
	uint32_t	b;

	r = px & 0xFF;
	g = (px >> 8) & 0xFF;
	b = (px >> 16) & 0xFF;
	if (red)
	{
		r = r + ((255 - r) * red >> 8);
		g = g - (g * red >> 9);
		b = b - (b * red >> 9);
	}
	if (white)
	{
		r = r + ((255 - r) * white >> 8);
		g = g + ((255 - g) * white >> 8);
		b = b + ((255 - b) * white >> 8);
	}
	return ((r * shade >> 8) | (g * shade >> 8) << 8
		| (b * shade >> 8) << 16 | (px & 0xFF000000));
}

void	pre_calc(t_cub *cub, t_door_ray *ray, t_tex_door *tex, t_doors *door)
{
	double	bottom;

	if (ray->prep_dist <= 0.1)
		ray->prep_dist = 0.1;
	tex->line_height = (int)(HEIGHT / ray->prep_dist);
	tex->top = HEIGHT / 2.0 - tex->line_height / 2.0;
	bottom = tex->top + tex->line_height * door->height;
	tex->draw_start = (int)tex->top;
	if (tex->draw_start < 0)
		tex->draw_start = 0;
	tex->draw_end = (int)bottom;
	if (tex->draw_end > HEIGHT)
		tex->draw_end = HEIGHT;
	if (ray->side == 0)
		tex->wx = cub->player.pos.y + (ray->prep_dist * ray->ray_dir.y);
	else
		tex->wx = cub->player.pos.x + (ray->prep_dist * ray->ray_dir.x);
	tex->wx -= floor(tex->wx);
}

void	door_tex_coords(t_tex_door *tex, t_door_ray *ray, t_doors *door,
		mlx_texture_t *t)
{
	tex->t = t;
	tex->tx = (tex->wx * tex->t->width);
	if (ray->side == 0 && ray->ray_dir.x > 0)
		tex->tx = tex->t->width - tex->tx - 1;
	if (ray->side == 1 && ray->ray_dir.y < 0)
		tex->tx = tex->t->width - tex->tx - 1;
	tex->step = 1.0 * tex->t->height / tex->line_height;
	tex->tex_pos = (tex->draw_start - tex->top) * tex->step
		+ (1.0 - door->height) * tex->t->height;
}
