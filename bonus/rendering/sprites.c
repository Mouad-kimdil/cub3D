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

void	render_weapon(t_cub *cub)
{
	int	x;
	int	y;

	update_weapon(cub, &x);
	while (++x < WIDTH)
	{
		cub->weapon[cub->sp - 1].elem.tex_x = (int)((float)x * cub->weapon[
				cub->sp - 1].tex->width / WIDTH);
		if (x > 0 && x < WIDTH)
		{
			y = -1;
			while (++y < HEIGHT)
			{
				cub->weapon[cub->sp - 1].elem.tex_y = (int)((float)y
						* cub->weapon[cub->sp - 1].tex->height / HEIGHT);
				if (cub->weapon[cub->sp - 1].elem.tex_y >= 0
					&& (uint32_t)cub->weapon[cub->sp - 1].elem.tex_y
					< cub->weapon[cub->sp - 1].tex->height
					&& cub->weapon[cub->sp - 1].elem.tex_x >= 0
					&& (uint32_t)cub->weapon[cub->sp - 1].elem.tex_x
					< cub->weapon[cub->sp - 1].tex->width)
					put_weapon_pixel(cub, x, y);
			}
		}
	}
}

void	render_hands(t_cub *cub)
{
	int	x;
	int	y;

	x = -1;
	while (++x < WIDTH)
	{
		cub->hands[cub->sp - 1].elem.tex_x = (int)((float)x
				* cub->hands[cub->sp - 1].tex->width / WIDTH);
		if (x > 0 && x < WIDTH)
		{
			y = -1;
			while (++y < HEIGHT)
			{
				cub->hands[cub->sp - 1].elem.tex_y = (int)((float)y
						* cub->hands[cub->sp - 1].tex->height / HEIGHT);
				if (cub->hands[cub->sp - 1].elem.tex_y >= 0
					&& (uint32_t)cub->hands[cub->sp - 1].elem.tex_y
					< cub->hands[cub->sp - 1].tex->height
					&& cub->hands[cub->sp - 1].elem.tex_x >= 0
					&& (uint32_t)cub->hands[cub->sp - 1].elem.tex_x
					< cub->hands[cub->sp - 1].tex->width)
					put_hands_pixel(cub, x, y);
			}
		}
	}
}

void	render_shot(t_cub *cub)
{
	int	x;
	int	y;

	update_shot(cub, &x);
	while (++x < WIDTH)
	{
		cub->shot[cub->sp - 1].elem.tex_x = (int)((float)x * cub->shot[
				cub->sp - 1].tex->width / WIDTH);
		if (x > 0 && x < WIDTH)
		{
			y = -1;
			while (++y < HEIGHT)
			{
				cub->shot[cub->sp - 1].elem.tex_y = (int)((float)y
						* cub->shot[cub->sp - 1].tex->height / HEIGHT);
				if (cub->shot[cub->sp - 1].elem.tex_y >= 0
					&& (uint32_t)cub->shot[cub->sp - 1].elem.tex_y
					< cub->shot[cub->sp - 1].tex->height
					&& cub->shot[cub->sp - 1].elem.tex_x >= 0
					&& (uint32_t)cub->shot[cub->sp - 1].elem.tex_x
					< cub->shot[cub->sp - 1].tex->width)
					put_shot_pixel(cub, x, y);
			}
		}
	}
}

void	reload_weapon(t_cub *cub)
{
	int	x;
	int	y;

	update_reload(cub, &x);
	while (++x < WIDTH)
	{
		cub->reload.elem.tex_x = (int)((float)x
				* cub->reload.tex->width / WIDTH);
		if (x > 0 && x < WIDTH)
		{
			y = -1;
			while (++y < HEIGHT)
			{
				cub->reload.elem.tex_y = (int)((float)y
						* cub->reload.tex->height / HEIGHT);
				if (cub->reload.elem.tex_y >= 0
					&& (uint32_t)cub->reload.elem.tex_y
					< cub->reload.tex->height
					&& cub->reload.elem.tex_x >= 0
					&& (uint32_t)cub->reload.elem.tex_x
					< cub->reload.tex->width)
					put_reload_pixel(cub, x, y);
			}
		}
	}
}

void	render_move(t_cub *cub)
{
	int	x;
	int	y;

	update_move(cub, &x);
	while (++x < WIDTH)
	{
		cub->move[cub->val].elem.tex_x = (int)((float)x
				* cub->move[cub->val].tex->width / WIDTH);
		if (x > 0 && x < WIDTH)
		{
			y = -1;
			while (++y < HEIGHT)
			{
				cub->move[cub->val].elem.tex_y = (int)((float)y
						* cub->move[cub->val].tex->height / HEIGHT);
				if (cub->move[cub->val].elem.tex_y >= 0
					&& (uint32_t)cub->move[cub->val].elem.tex_y
					< cub->move[cub->val].tex->height
					&& cub->move[cub->val].elem.tex_x >= 0
					&& (uint32_t)cub->move[cub->val].elem.tex_x
					< cub->move[cub->val].tex->width)
					put_move_pixel(cub, x, y);
			}
		}
	}
}
