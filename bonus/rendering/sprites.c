/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprites.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:23:30 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:23:31 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

int	bill_project(t_cub *cub, t_bill *b)
{
	t_vector	rel;
	double		inv;
	double		tx;
	double		unit;

	rel.x = b->pos.x - cub->player.pos.x;
	rel.y = b->pos.y - cub->player.pos.y;
	inv = 1.0 / (cub->player.plan.x * cub->player.dir.y
			- cub->player.dir.x * cub->player.plan.y);
	tx = inv * (cub->player.dir.y * rel.x - cub->player.dir.x * rel.y);
	b->depth = inv * (-cub->player.plan.y * rel.x
			+ cub->player.plan.x * rel.y);
	if (b->depth < 0.15)
		return (0);
	b->screen_x = (int)(WIDTH / 2.0 * (1 + tx / b->depth));
	unit = HEIGHT / b->depth;
	b->size = (int)(unit * b->scale);
	b->width = (int)(b->size * (double)b->tex->width / b->tex->height);
	b->floor_y = (int)(HEIGHT / 2.0 + unit / 2.0);
	b->top = b->floor_y - b->size + (int)(b->sink * b->size)
		- (int)(b->lift * unit);
	b->left = b->screen_x - b->width / 2;
	return (b->size > 1 && b->width > 1);
}

static void	bill_column(t_cub *cub, t_bill *b, int x)
{
	uint32_t	*col;
	uint32_t	*dst;
	uint32_t	px;
	int			y;
	int			end;

	col = (uint32_t *)b->tex->pixels + (size_t)((x - b->left)
			* (int)b->tex->width / b->width) * b->tex->height;
	dst = (uint32_t *)cub->img->pixels + x;
	y = b->top;
	if (y < 0)
		y = 0;
	end = b->top + b->size;
	if (end > b->floor_y)
		end = b->floor_y;
	if (end > HEIGHT)
		end = HEIGHT;
	while (y < end)
	{
		px = col[(y - b->top) * (int)b->tex->height / b->size];
		if (px & 0xFF000000)
			dst[y * WIDTH] = tint_px(px, b->shade, b->red, b->white);
		y++;
	}
}

void	render_bill(t_cub *cub, t_bill *b)
{
	int	x;
	int	end;

	if (!bill_project(cub, b))
		return ;
	b->shade = fog_shade(b->depth) * b->bright >> 8;
	x = b->left;
	if (x < 0)
		x = 0;
	end = b->left + b->width;
	if (end > WIDTH)
		end = WIDTH;
	while (x < end)
	{
		if (b->depth < cub->raycast.zbuffer[x])
			bill_column(cub, b, x);
		x++;
	}
}

void	enemy_bill(t_sprite *s, t_bill *b)
{
	b->pos = s->pos;
	b->tex = s->text;
	b->scale = s->scale;
	b->lift = (sin(s->bob) + 1.0) * 0.015;
	b->sink = 0;
	b->bright = 256;
	b->red = 0;
	b->white = 0;
	if (s->kind == KIND_TANK)
		b->red = 45;
	if (s->windup > 0)
		b->white = (int)(60 + 170 * (1 - s->windup / ENEMY_WINDUP));
	if (s->hit_timer > 0)
		b->red = 140;
	if (s->state == DYING)
	{
		b->sink = s->death_timer / DEATH_TIME;
		if (b->sink > 1)
			b->sink = 1;
		b->bright = (int)(256 * (1 - 0.6 * b->sink));
		b->red = 90;
	}
}

void	pickup_bill(t_cub *cub, t_pickup *p, t_bill *b)
{
	b->pos = p->pos;
	b->tex = cub->pickup_tex[p->type];
	b->scale = 0.3;
	b->lift = 0.06 + sin(p->bob) * 0.04;
	b->sink = 0;
	b->bright = 256;
	b->red = 0;
	b->white = 0;
}
