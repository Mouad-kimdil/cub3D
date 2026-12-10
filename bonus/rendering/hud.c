/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hud.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 19:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

t_rect	rect(int x, int y, int w, int h)
{
	t_rect	r;

	r.x = x;
	r.y = y;
	r.w = w;
	r.h = h;
	return (r);
}

void	draw_rect(t_cub *cub, t_rect r, uint32_t color)
{
	int	x;
	int	y;

	y = r.y - 1;
	while (++y < r.y + r.h)
	{
		x = r.x - 1;
		while (++x < r.x + r.w)
		{
			if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
				mlx_put_pixel(cub->img, x, y, color);
		}
	}
}

static void	draw_health_bar(t_cub *cub)
{
	uint32_t	color;

	color = 0x3CC83CFF;
	if (cub->hp <= 60)
		color = 0xE6C832FF;
	if (cub->hp <= 30)
		color = 0xDC3232FF;
	draw_rect(cub, rect(14, HEIGHT - 32, 164, 18), 0xD8D8D8FF);
	draw_rect(cub, rect(16, HEIGHT - 30, 160, 14), 0x1E1E1EFF);
	draw_rect(cub, rect(16, HEIGHT - 30, 160 * cub->hp / MAX_HP, 14), color);
}

static void	update_hud_text(t_cub *cub)
{
	char	buf[TEXT_LEN];

	buf[0] = '\0';
	num_add(buf, cub->hp);
	set_text(cub, T_HP, buf);
	buf[0] = '\0';
	if (cub->sp == 1)
		str_add(buf, "KNIFE");
	else
	{
		num_add(buf, cub->reload.reload);
		str_add(buf, " / ");
		num_add(buf, cub->ammo);
	}
	set_text(cub, T_AMMO, buf);
}

void	draw_hud(t_cub *cub)
{
	char	buf[TEXT_LEN];

	draw_health_bar(cub);
	update_hud_text(cub);
	buf[0] = '\0';
	if (cub->stage >= 0)
	{
		str_add(buf, "STAGE ");
		num_add(buf, cub->stage + 1);
		str_add(buf, "   ");
	}
	if (cub->total_enemies > 0)
	{
		str_add(buf, "ENEMIES LEFT ");
		num_add(buf, cub->total_enemies - cub->kills);
	}
	set_text(cub, T_KILLS, buf);
}
