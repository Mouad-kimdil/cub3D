/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doors_render.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 19:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	tex_helper(t_cub *cub, t_door_ray *ray, t_doors *door, t_tex_door *tex)
{
	uint32_t	*dst;
	uint32_t	*col;
	uint32_t	c;
	int			y;
	int			shade;

	if (tex->tx < 0 || tex->tx >= (long)tex->t->width)
		return ;
	shade = fog_shade(door->distance);
	if (tex->t != door->door)
		shade = fog_shade(ray->prep_dist) * SECRET_SHADE >> 8;
	col = (uint32_t *)tex->t->pixels + tex->tx * tex->t->height;
	dst = (uint32_t *)cub->img->pixels + ray->ray;
	y = tex->draw_start - 1;
	while (++y < tex->draw_end)
	{
		tex->tex_y = (long)tex->tex_pos;
		if (tex->tex_y >= (long)tex->t->height)
			tex->tex_y = tex->t->height - 1;
		if (tex->tex_y < 0)
			tex->tex_y = 0;
		tex->tex_pos += tex->step;
		c = fog_px(col[tex->tex_y], shade);
		if (c != 0xFF000000 || tex->t != door->door)
			dst[y * WIDTH] = c;
	}
}

void	door_text(t_cub *cub, t_door_ray *ray, t_doors *door)
{
	t_tex_door	tex;

	if (door->state == OPEN && ray->prep_dist <= 0.9)
		return ;
	pre_calc(cub, ray, &tex, door);
	door_tex_coords(&tex, ray, door, door->door);
	tex_helper(cub, ray, door, &tex);
}

/* A closed secret door wears the stage's own wall texture for the side it
 * is seen from, shaded like a wall but a bit darker: a hint for players
 * who look closely. Once opened it shows its open texture. */
static mlx_texture_t	*secret_texture(t_cub *cub, t_door_ray *ray,
		t_doors *door)
{
	if (door->state == OPEN)
		return (door->door);
	if (ray->side == HIT_VER && ray->ray_dir.x > 0)
		return (cub->textures.east.png_texture);
	if (ray->side == HIT_VER)
		return (cub->textures.west.png_texture);
	if (ray->ray_dir.y < 0)
		return (cub->textures.north.png_texture);
	return (cub->textures.south.png_texture);
}

void	door_t(t_cub *cub, t_door_ray *ray, t_doors *door)
{
	t_tex_door	tex;

	pre_calc(cub, ray, &tex, door);
	door_tex_coords(&tex, ray, door, secret_texture(cub, ray, door));
	tex_helper(cub, ray, door, &tex);
}

void	render_door(t_cub *cub, t_doors *door)
{
	int	i;

	i = 0;
	while (i < door->nrays)
	{
		if (door->type == SLIDE_UP)
			door_text(cub, &door->rays[i], door);
		else if (door->type == HIDDEN)
			door_t(cub, &door->rays[i], door);
		i++;
	}
}
