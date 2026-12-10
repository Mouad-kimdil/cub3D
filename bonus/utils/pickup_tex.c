/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pickup_tex.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 19:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

static mlx_texture_t	*new_texture(uint32_t w, uint32_t h)
{
	mlx_texture_t	*t;

	t = malloc(sizeof(mlx_texture_t));
	if (!t)
		return (NULL);
	t->width = w;
	t->height = h;
	t->bytes_per_pixel = 4;
	t->pixels = malloc(w * h * 4);
	if (!t->pixels)
	{
		free(t);
		return (NULL);
	}
	return (t);
}

static uint32_t	health_px(int x, int y)
{
	if (x < 4 || x > 27 || y < 6 || y > 27)
		return (0);
	if (x == 4 || x == 27 || y == 6 || y == 27)
		return (0x7A7A7AFF);
	if ((x >= 13 && x <= 18 && y >= 10 && y <= 23)
		|| (y >= 14 && y <= 19 && x >= 8 && x <= 23))
		return (0xD62828FF);
	return (0xF2F2F2FF);
}

static uint32_t	ammo_px(int x, int y)
{
	int	col;

	col = (x >= 7 && x <= 10) || (x >= 14 && x <= 17)
		|| (x >= 21 && x <= 24);
	if (x >= 3 && x <= 28 && y >= 16 && y <= 28)
	{
		if (x == 3 || x == 28 || y == 16 || y == 28)
			return (0x2A3315FF);
		return (0x56662EFF);
	}
	if (col && y >= 9 && y < 16)
		return (0xD9A82BFF);
	if (col && y >= 5 && y < 9 && (x % 7 == 1 || x % 7 == 2))
		return (0xB86B30FF);
	return (0);
}

static void	fill_tex(mlx_texture_t *t, int type)
{
	uint32_t	x;
	uint32_t	y;
	uint32_t	c;
	uint8_t		*p;

	y = 0;
	while (y < t->height)
	{
		x = 0;
		while (x < t->width)
		{
			c = ammo_px(x, y);
			if (type == PICK_HEALTH)
				c = health_px(x, y);
			p = &t->pixels[(y * t->width + x) * 4];
			p[0] = c >> 24;
			p[1] = c >> 16;
			p[2] = c >> 8;
			p[3] = c;
			x++;
		}
		y++;
	}
}

void	make_pickup_textures(t_cub *cub)
{
	int	i;

	i = 0;
	while (i < 2)
	{
		cub->pickup_tex[i] = new_texture(32, 32);
		if (!cub->pickup_tex[i])
			ft_exit(MALLOC_FAILURE, cub, 1);
		fill_tex(cub->pickup_tex[i], i);
		transpose_texture(cub, cub->pickup_tex[i]);
		i++;
	}
}
