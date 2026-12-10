/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tex_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 19:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	transpose_texture(t_cub *cub, mlx_texture_t *t)
{
	uint32_t	*px;
	uint32_t	*src;
	uint32_t	x;
	uint32_t	y;

	px = malloc((size_t)t->width * t->height * 4);
	if (!px)
		ft_exit(MALLOC_FAILURE, cub, 1);
	src = (uint32_t *)t->pixels;
	y = 0;
	while (y < t->height)
	{
		x = 0;
		while (x < t->width)
		{
			px[(size_t)x * t->height + y] = src[(size_t)y * t->width + x];
			x++;
		}
		y++;
	}
	free(t->pixels);
	t->pixels = (uint8_t *)px;
}

void	clear_loading_bar(mlx_texture_t *t)
{
	int	x;
	int	y;

	y = (int)(LB_Y0 * HEIGHT);
	while (y < (int)(LB_Y1 * HEIGHT))
	{
		x = (int)(LB_X0 * WIDTH);
		while (x < (int)(LB_X1 * WIDTH))
		{
			((uint32_t *)t->pixels)[y * WIDTH + x] = 0;
			x++;
		}
		y++;
	}
}

void	prepare_textures(t_cub *cub)
{
	int	i;

	transpose_texture(cub, cub->open_hidden_png);
	transpose_texture(cub, cub->close_hidden_png);
	i = 0;
	while (i < ENEMY_TEXTURES)
	{
		transpose_texture(cub, cub->enemy_tex[i]);
		i++;
	}
}

void	load_stage_textures(t_cub *cub)
{
	t_textures	*t;

	t = &cub->textures;
	t->north.png_texture = mlx_load_png(t->north.path);
	t->south.png_texture = mlx_load_png(t->south.path);
	t->east.png_texture = mlx_load_png(t->east.path);
	t->west.png_texture = mlx_load_png(t->west.path);
	t->ceil.png_texture = mlx_load_png(t->ceil.path);
	t->floor.png_texture = mlx_load_png(t->floor.path);
	if (!t->north.png_texture || !t->south.png_texture
		|| !t->east.png_texture || !t->west.png_texture
		|| !t->ceil.png_texture || !t->floor.png_texture)
		ft_error(cub, 1);
	transpose_texture(cub, t->north.png_texture);
	transpose_texture(cub, t->south.png_texture);
	transpose_texture(cub, t->east.png_texture);
	transpose_texture(cub, t->west.png_texture);
}
