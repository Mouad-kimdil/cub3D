/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   weapon_render.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 19:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

static void	draw_hitmark(t_cub *cub)
{
	int	i;

	i = 7;
	while (i <= 11)
	{
		mlx_put_pixel(cub->img, WIDTH / 2 + i, HEIGHT / 2 + i, 0xFF3030FF);
		mlx_put_pixel(cub->img, WIDTH / 2 - i, HEIGHT / 2 + i, 0xFF3030FF);
		mlx_put_pixel(cub->img, WIDTH / 2 + i, HEIGHT / 2 - i, 0xFF3030FF);
		mlx_put_pixel(cub->img, WIDTH / 2 - i, HEIGHT / 2 - i, 0xFF3030FF);
		i++;
	}
}

void	draw_crosshair(t_cub *cub)
{
	uint32_t	color;
	int			i;
	int			j;

	color = 0xFFFFFFFF;
	if (cub->hitmark > 0)
		color = 0xFF3030FF;
	i = -1;
	while (i <= 1)
	{
		j = -5;
		while (j <= 5)
		{
			mlx_put_pixel(cub->img, WIDTH / 2 + i, HEIGHT / 2 + j, color);
			mlx_put_pixel(cub->img, WIDTH / 2 + j, HEIGHT / 2 + i, color);
			j++;
		}
		i++;
	}
	if (cub->hitmark > 0)
		draw_hitmark(cub);
}

void	render_weapon(t_cub *cub)
{
	int	ox;
	int	oy;

	if (!cub->weapon_tex)
		return ;
	ox = (int)(sin(cub->walk) * 8 * cub->sway);
	oy = (int)(fabs(cos(cub->walk)) * 7 * cub->sway + cub->recoil);
	blit_overlay(cub, cub->weapon_tex, ox, oy);
}

int	anim_tick(int *frame, double *timer, int count, double dt)
{
	if (*frame >= count - 1)
	{
		*frame = 0;
		*timer = 0;
	}
	*timer += dt;
	while (*timer >= ANIM_FRAME && *frame < count - 1)
	{
		*timer -= ANIM_FRAME;
		(*frame)++;
	}
	return (*frame >= count - 1);
}
