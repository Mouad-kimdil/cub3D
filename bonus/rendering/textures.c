/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/14 11:13:41 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/22 15:00:36 by hel-asli         ###   ########.fr       */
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
