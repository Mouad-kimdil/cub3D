/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   effects.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 19:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

static void	blit_row(uint32_t *dst, uint32_t *src, int ox)
{
	int	x;
	int	sx;

	x = 0;
	while (x < WIDTH)
	{
		sx = x - ox;
		if (sx < 0)
			sx = 0;
		else if (sx >= WIDTH)
			sx = WIDTH - 1;
		if (src[sx])
			dst[x] = src[sx];
		x++;
	}
}

void	blit_overlay(t_cub *cub, mlx_texture_t *tex, int ox, int oy)
{
	uint32_t	*src;
	uint32_t	*dst;
	int			y;
	int			sy;

	src = (uint32_t *)tex->pixels;
	dst = (uint32_t *)cub->img->pixels;
	y = 0;
	while (y < HEIGHT)
	{
		sy = y - oy;
		if (sy < 0)
			sy = 0;
		else if (sy >= HEIGHT)
			sy = HEIGHT - 1;
		blit_row(dst + y * WIDTH, src + sy * WIDTH, ox);
		y++;
	}
}

void	dim_screen(t_cub *cub, int factor)
{
	uint8_t	*p;
	int		i;

	if (factor >= 256)
		return ;
	if (factor < 0)
		factor = 0;
	p = cub->img->pixels;
	i = 0;
	while (i < WIDTH * HEIGHT * 4)
	{
		p[i] = p[i] * factor >> 8;
		p[i + 1] = p[i + 1] * factor >> 8;
		p[i + 2] = p[i + 2] * factor >> 8;
		i += 4;
	}
}

static void	apply_red(t_cub *cub, int strength)
{
	uint8_t	*p;
	int		i;
	int		a;

	i = 0;
	while (i < WIDTH * HEIGHT)
	{
		a = cub->vignette[i] * strength >> 8;
		if (a)
		{
			p = &cub->img->pixels[i * 4];
			p[0] = p[0] + ((255 - p[0]) * a >> 8);
			p[1] = p[1] - (p[1] * a >> 8);
			p[2] = p[2] - (p[2] * a >> 8);
		}
		i++;
	}
}

void	apply_effects(t_cub *cub)
{
	int	s;

	s = 0;
	if (cub->hurt > 0)
		s = (int)(cub->hurt / HURT_TIME * 220);
	if (cub->hp > 0 && cub->hp <= 30)
		s += (int)(70 + 40 * sin(cub->time * 5));
	if (cub->state == STATE_DEAD)
		s = 256;
	if (s > 256)
		s = 256;
	if (s > 0)
		apply_red(cub, s);
	if (cub->state == STATE_DEAD || cub->state == STATE_WON)
		dim_screen(cub, 110);
	else if (cub->fade > 0)
		dim_screen(cub, (int)(256 * (1 - cub->fade)));
}
