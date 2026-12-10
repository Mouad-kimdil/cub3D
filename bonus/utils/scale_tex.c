/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scale_tex.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 19:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

static void	resize_row(mlx_texture_t *t, uint32_t *dst, uint32_t sy,
		uint32_t w)
{
	uint32_t	*src;
	uint32_t	x;

	src = (uint32_t *)t->pixels + (size_t)sy * t->width;
	x = 0;
	while (x < w)
	{
		dst[x] = src[x * t->width / w];
		x++;
	}
}

int	resize_texture(mlx_texture_t *t, uint32_t w, uint32_t h)
{
	uint32_t	*px;
	uint32_t	y;

	px = malloc((size_t)w * h * 4);
	if (!px)
		return (0);
	y = 0;
	while (y < h)
	{
		resize_row(t, px + (size_t)y * w, y * t->height / h, w);
		y++;
	}
	free(t->pixels);
	t->pixels = (uint8_t *)px;
	t->width = w;
	t->height = h;
	return (1);
}

mlx_texture_t	*load_overlay(char *path)
{
	mlx_texture_t	*t;
	uint32_t		i;

	t = mlx_load_png(path);
	if (!t)
		return (NULL);
	if (!resize_texture(t, WIDTH, HEIGHT))
	{
		mlx_delete_texture(t);
		return (NULL);
	}
	i = 0;
	while (i < WIDTH * HEIGHT)
	{
		if (t->pixels[i * 4 + 3] <= 10)
			((uint32_t *)t->pixels)[i] = 0;
		i++;
	}
	return (t);
}

void	load_enemy_textures(t_cub *cub)
{
	mlx_texture_t	*t;
	int				i;

	i = 0;
	while (i < ENEMY_TEXTURES)
	{
		t = mlx_load_png(cub->sprite_path[i]);
		if (!t)
			ft_error(cub, 1);
		cub->enemy_tex[i] = t;
		if (t->height > ENEMY_TEX_H && !resize_texture(t,
				t->width * ENEMY_TEX_H / t->height, ENEMY_TEX_H))
			ft_exit(MALLOC_FAILURE, cub, 1);
		i++;
	}
}
