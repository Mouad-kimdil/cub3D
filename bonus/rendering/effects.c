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

/* Red only on the screen side the last hit came from. The attacker's
 * position is turned into camera space every frame, so the mark follows
 * the player's rotation. */
static void	apply_hit_dir(t_cub *cub, int strength)
{
	uint8_t		w[256];
	t_vector	v;
	double		plen;
	double		ang;
	double		c;
	uint8_t		*p;
	int			i;
	int			a;

	v.x = cub->hurt_from.x - cub->player.pos.x;
	v.y = cub->hurt_from.y - cub->player.pos.y;
	plen = hypot(cub->player.plan.x, cub->player.plan.y);
	ang = atan2(-(v.x * cub->player.dir.x + v.y * cub->player.dir.y),
			(v.x * cub->player.plan.x + v.y * cub->player.plan.y) / plen);
	i = -1;
	while (++i < 256)
	{
		c = cos(i / 255.0 * 2 * M_PI - M_PI - ang);
		w[i] = (uint8_t)(c > 0 ? c * c * 255 : 0);
	}
	i = -1;
	while (++i < WIDTH * HEIGHT)
	{
		a = (cub->vignette[i] * w[cub->pix_angle[i]] >> 8) * strength >> 8;
		if (!a)
			continue ;
		p = &cub->img->pixels[i * 4];
		p[0] = p[0] + ((255 - p[0]) * a >> 8);
		p[1] = p[1] - (p[1] * a >> 8);
		p[2] = p[2] - (p[2] * a >> 8);
	}
}

/* Warm light from the middle of the screen for a few frames after a shot. */
static void	apply_flash(t_cub *cub)
{
	uint8_t	*p;
	int		s;
	int		i;
	int		a;

	s = (int)(cub->flash / FLASH_TIME * 170);
	i = -1;
	while (++i < WIDTH * HEIGHT)
	{
		a = (255 - cub->vignette[i]) * s >> 8;
		p = &cub->img->pixels[i * 4];
		p[0] = p[0] + ((255 - p[0]) * a >> 8);
		p[1] = p[1] + ((255 - p[1]) * a * 3 >> 10);
		p[2] = p[2] + ((255 - p[2]) * a >> 10);
	}
}

void	apply_effects(t_cub *cub)
{
	int	s;

	if (cub->flash > 0)
		apply_flash(cub);
	if (cub->hurt > 0 && cub->hurt_dir && cub->state != STATE_DEAD)
		apply_hit_dir(cub, (int)(cub->hurt / HURT_TIME * 256));
	s = 0;
	if (cub->hp > 0 && cub->hp <= 30)
		s = (int)(70 + 40 * sin(cub->time * 5));
	if (cub->state == STATE_DEAD)
		s = 256;
	if (s > 0)
		apply_red(cub, s);
	if (cub->state == STATE_DEAD || cub->state == STATE_WON
		|| cub->state == STATE_PAUSED)
		dim_screen(cub, 110);
	else if (cub->fade > 0)
		dim_screen(cub, (int)(256 * (1 - cub->fade)));
}
