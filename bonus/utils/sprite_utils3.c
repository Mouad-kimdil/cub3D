/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_utils3.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:02:48 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:22:22 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

int	is_valid_pixel(t_cub *cub, t_sprite *sprite)
{
	return (cub->vars.elem.tex_y >= 0 && (uint32_t)cub->vars.elem.tex_y
		< sprite->text->height
		&& cub->vars.elem.tex_x >= 0
		&& (uint32_t)cub->vars.elem.tex_x
		< sprite->text->width);
}

void	calculate_sprite_tex_y(t_cub *cub, t_sprite *sprite, int y)
{
	cub->vars.elem.d = (y) * 256 - HEIGHT * 128
		+ cub->vars.sprite_height * 128;
	cub->vars.elem.tex_y = ((cub->vars.elem.d
				* sprite->text->height)
			/ cub->vars.sprite_height) / 256;
	if (cub->vars.elem.tex_y < 0)
		cub->vars.elem.tex_y += sprite->text->height;
}

void	render_sprites(t_cub *cub, t_sprite *sprite)
{
	int	stripe;
	int	y;

	clamp_sprite_dimensions(cub, sprite, &stripe);
	while (++stripe < cub->vars.draw_end_x)
	{
		cub->vars.elem.tex_x = (int)(256 * ((stripe
						- (-cub->vars.sprite_width / 2
							+ cub->vars.sprite_screen_x))
					* sprite->text->width / cub->vars.sprite_width) / 256);
		if (cub->vars.transform_y > 0 && stripe > 0 && stripe
			< WIDTH && cub->vars.transform_y < cub->raycast.zbuffer[stripe])
		{
			y = cub->vars.draw_start_y - 1;
			while (++y < cub->vars.draw_end_y)
			{
				calculate_sprite_tex_y(cub, sprite, y);
				if (is_valid_pixel(cub, sprite))
					put_sprite_pixel(cub, sprite, stripe, y);
			}
		}
	}
}
