/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_page.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 22:20:58 by hamza             #+#    #+#             */
/*   Updated: 2025/02/22 23:18:33 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	loading_calc(t_cub *cub)
{
	cub->game.elem.colors.pixel = &cub->game.tex->pixels[
		(cub->game.elem.tex_y * cub->game.tex->width
			+ cub->game.elem.tex_x) * 4];
	cub->game.elem.colors.red = cub->game.elem.colors.pixel[0];
	cub->game.elem.colors.green = cub->game.elem.colors.pixel[1];
	cub->game.elem.colors.blue = cub->game.elem.colors.pixel[2];
	cub->game.elem.colors.alpha = cub->game.elem.colors.pixel[3];
	cub->game.elem.color = ((cub->game.elem.colors.red << 24)
			| (cub->game.elem.colors.green << 16)
			| (cub->game.elem.colors.blue << 8)
			| (cub->game.elem.colors.alpha));
}

void	loading_screen(t_cub *cub)
{
	int	x;
	int	y;

	x = 0;
	while (x < WIDTH)
	{
		cub->game.elem.tex_x = (int)((float)x * cub->game.tex->width / WIDTH);
		y = 0;
		while (y < HEIGHT)
		{
			cub->game.elem.tex_y = (int)((float)y
					* cub->game.tex->height / HEIGHT);
			if (cub->game.elem.tex_y >= 0 && (uint32_t)cub->game.elem.tex_y
				< cub->game.tex->height && cub->game.elem.tex_x >= 0
				&& (uint32_t)cub->game.elem.tex_x < cub->game.tex->width)
			{
				loading_calc(cub);
				if (cub->game.elem.colors.alpha > 0)
					mlx_put_pixel(cub->img, x, y, cub->game.elem.color);
			}
			y++;
		}
		x++;
	}
}

void	load_page(t_cub *cub)
{
	pthread_mutex_lock(&cub->game.load_mutex);
	if (cub->game.loading_complete == STATE_LOADING)
		loading_screen(cub);
	else
	{
		draw_crosshair(cub);
		if (cub->reload.check == 1)
			reload_weapon(cub);
		else if (cub->shot[cub->sp - 1].check == 1)
			render_shot(cub);
		else if (cub->move[cub->val].tr == 1)
			render_move(cub);
		else if (cub->hands[cub->sp - 1].tr == 0)
			render_hands(cub);
		else if (cub->hands[cub->sp - 1].tr == 1)
			render_weapon(cub);
	}
	pthread_mutex_unlock(&cub->game.load_mutex);
}
