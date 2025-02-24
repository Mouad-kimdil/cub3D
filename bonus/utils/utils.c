/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hamza <hamza@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:02:24 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/24 22:27:44 by hamza            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

int	get_rgb(t_color *color)
{
	return (color->r << 24 | color->g << 16 | color->b << 8 | 0xFF);
}

int	get_random_value(void)
{
	return ((rand() % 12) + 1);
}

uint32_t	get_color_fog(uint8_t *pixel, float distance)
{
	unsigned char	red;
	unsigned char	green;
	unsigned char	blue;
	unsigned char	alpha;
	uint32_t		color;

	if (distance < 1.0)
		distance = 1.0;
	if (pixel[0] == 0 && pixel[1] == 0 && pixel[2] == 0 && pixel[3] == 255)
	{
		red = pixel[0];
		green = pixel[1];
		blue = pixel[2];
		alpha = pixel[3];
	}
	else
	{
		red = pixel[0] / distance;
		green = pixel[1] / distance;
		blue = pixel[2] / distance;
		alpha = pixel[3];
	}
	color = (red << 24) | (green << 16) | (blue << 8) | alpha;
	return (color);
}

void pre_calc(t_cub *cub, t_door_ray *ray, t_tex_door *tex, t_doors *door)
{
	tex->line_height = (int)(HEIGHT / ray->prep_dist);
	tex->draw_start = HEIGHT / 2 - tex->line_height / 2;
	if (tex->draw_start < 0)
		tex->draw_start = 0;
	tex->draw_end = tex->draw_start + (tex->line_height * door->height);
	if (tex->draw_end >= HEIGHT)
		tex->draw_end = HEIGHT - 1;
	if (ray->side == 0)
		tex->wx = cub->player.pos.y + (ray->prep_dist * ray->ray_dir.y);
	else
		tex->wx = cub->player.pos.x + (ray->prep_dist * ray->ray_dir.x);
	tex->wx -= floor(tex->wx);
}

