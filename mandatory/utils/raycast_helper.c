/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_helper.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/24 20:41:47 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/24 20:52:37 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D.h"

void	raycast_calc(t_cub *cub, int ray)
{
	cub->raycast.camera_x = 2 * ray / (float)WIDTH - 1;
	cub->raycast.ray_dir.x = cub->player.dir.x + cub->player.plan.x
		* cub->raycast.camera_x;
	cub->raycast.ray_dir.y = cub->player.dir.y + cub->player.plan.y
		* cub->raycast.camera_x;
	cub->raycast.map_pos.x = (int)cub->player.pos.x;
	cub->raycast.map_pos.y = (int)cub->player.pos.y;
	cub->raycast.delta_dist.x = fabs(1 / cub->raycast.ray_dir.x);
	cub->raycast.delta_dist.y = fabs(1 / cub->raycast.ray_dir.y);
}

void	tex_helper(t_cub *cub, long tex_y, int ray, int y)
{
	uint32_t	color;
	uint8_t		*pixel;

	if (cub->raycast.tx >= 0 && cub->raycast.tx
		< (long)cub->raycast.target_texture->width
		&& tex_y >= 0 && tex_y < (long)cub->raycast.target_texture->height)
	{
		pixel = &cub->raycast.target_texture->pixels[(tex_y
				* cub->raycast.target_texture->width
				+ cub->raycast.tx) * 4];
		color = (pixel[0] << 24) | (pixel[1] << 16)
			| (pixel[2] << 8) | pixel[3];
		mlx_put_pixel(cub->img, ray, y, color);
	}
}

int	get_rgb(t_color *color)
{
	return (color->r << 24 | color->g << 16 | color->b << 8 | 0xFF);
}
