/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/31 16:40:04 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/24 20:53:02 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D.h"

void	load_text(t_cub *cub)
{
	cub->textures.north.png_texture = mlx_load_png(cub->textures.north.path);
	cub->textures.south.png_texture = mlx_load_png(cub->textures.south.path);
	cub->textures.east.png_texture = mlx_load_png(cub->textures.east.path);
	cub->textures.west.png_texture = mlx_load_png(cub->textures.west.path);
	if (!cub->textures.north.png_texture || !cub->textures.south.png_texture
		|| !cub->textures.east.png_texture || !cub->textures.west.png_texture)
		ft_error(cub, 1);
	cub->ceil_color = get_rgb(&cub->map.ceil);
	cub->floor_color = get_rgb(&cub->map.floor);
}

void	clean_text(t_cub *cub)
{
	mlx_delete_texture(cub->textures.east.png_texture);
	mlx_delete_texture(cub->textures.west.png_texture);
	mlx_delete_texture(cub->textures.north.png_texture);
	mlx_delete_texture(cub->textures.south.png_texture);
}

void	mapping_prep_help(t_cub *cub, double wx)
{
	cub->raycast.tx = (wx * cub->raycast.target_texture->width);
	if (cub->raycast.side == HIT_VER && cub->raycast.ray_dir.x > 0)
		cub->raycast.tx = cub->raycast.target_texture->width
			- cub->raycast.tx - 1;
	if (cub->raycast.side == HIT_HOR && cub->raycast.ray_dir.y < 0)
		cub->raycast.tx = cub->raycast.target_texture->width
			- cub->raycast.tx - 1;
}

void	mapping_prep(t_cub *cub)
{
	double	wx;

	if (cub->raycast.side == HIT_VER)
		wx = cub->player.pos.y + (cub->raycast.perp_wall_dist
				* cub->raycast.ray_dir.y);
	else
		wx = cub->player.pos.x + (cub->raycast.perp_wall_dist
				* cub->raycast.ray_dir.x);
	wx -= floor(wx);
	if (cub->raycast.side == HIT_VER)
	{
		if (cub->raycast.ray_dir.x > 0)
			cub->raycast.target_texture = cub->textures.east.png_texture;
		else
			cub->raycast.target_texture = cub->textures.west.png_texture;
	}
	else
	{
		if (cub->raycast.ray_dir.y > 0)
			cub->raycast.target_texture = cub->textures.south.png_texture;
		else
			cub->raycast.target_texture = cub->textures.north.png_texture;
	}
	mapping_prep_help(cub, wx);
}

void	texture_mapping(t_cub *cub, int ray)
{
	int			y;
	double		step;
	double		tex_pos;
	long		tex_y;

	step = 1.0 * cub->raycast.target_texture->height
		/ cub->raycast.line_height;
	tex_pos = (cub->raycast.draw_start - HEIGHT / 2
			+ cub->raycast.line_height / 2) * step;
	y = cub->raycast.draw_start;
	while (y < cub->raycast.draw_end)
	{
		tex_y = (int)tex_pos % cub->raycast.target_texture->height;
		if (tex_y < 0)
			tex_y += cub->raycast.target_texture->height;
		tex_pos += step;
		tex_helper(cub, tex_y, ray, y);
		y++;
	}
}
