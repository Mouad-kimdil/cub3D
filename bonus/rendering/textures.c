/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/02 00:07:23 by mkimdil           #+#    #+#             */
/*   Updated: 2025/03/02 00:07:26 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

static int	plane_coord(double world, uint32_t size)
{
	int	t;

	t = (int)((world - floor(world)) * size);
	if (t < 0)
		t = 0;
	if (t >= (int)size)
		t = size - 1;
	return (t);
}

static void	plane_pixel(t_cub *cub, int ray, int y, mlx_texture_t *tex)
{
	float	d;
	int		tx;
	int		ty;

	d = cub->row_dist[y];
	tx = plane_coord(cub->player.pos.x + d * cub->raycast.ray_dir.x,
			tex->width);
	ty = plane_coord(cub->player.pos.y + d * cub->raycast.ray_dir.y,
			tex->height);
	((uint32_t *)cub->img->pixels)[y * WIDTH + ray] = fog_px(
			((uint32_t *)tex->pixels)[ty * tex->width + tx],
			cub->row_shade[y]);
}

void	floor_texture(t_cub *cub, int ray, int y)
{
	while (y < HEIGHT)
	{
		plane_pixel(cub, ray, y, cub->textures.floor.png_texture);
		y++;
	}
}

void	ceil_texture(t_cub *cub, int ray, int y)
{
	while (y < cub->raycast.draw_start)
	{
		plane_pixel(cub, ray, y, cub->textures.ceil.png_texture);
		y++;
	}
}
