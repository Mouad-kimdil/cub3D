/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_utils2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:02:54 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:22:16 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	compute_sprite_transform(t_cub *cub, t_sprite *sprite)
{
	cub->vars.sprite_x = sprite->x - cub->player.pos.x;
	cub->vars.sprite_y = sprite->y - cub->player.pos.y;
	cub->vars.inv_matrix = 1.0 / ((cub->player.plan.x
				* cub->player.dir.y) - (cub->player.dir.x
				* cub->player.plan.y));
	cub->vars.transform_x = cub->vars.inv_matrix * (cub->player.dir.y
			* cub->vars.sprite_x - cub->player.dir.x * cub->vars.sprite_y);
	cub->vars.transform_y = cub->vars.inv_matrix * (-cub->player.plan.y
			* cub->vars.sprite_x + cub->player.plan.x * cub->vars.sprite_y);
	cub->vars.sprite_screen_x = (int)(WIDTH / 2) *(1 + cub->vars.transform_x
			/ cub->vars.transform_y);
	cub->vars.sprite_height = abs((int)((HEIGHT / cub->vars.transform_y)));
	cub->vars.draw_start_y = -cub->vars.sprite_height / 2 + HEIGHT / 2;
}

void	clamp_sprite_dimensions(t_cub *cub, t_sprite *sprite, int *stripe)
{
	compute_sprite_transform(cub, sprite);
	if (cub->vars.draw_start_y < 0)
		cub->vars.draw_start_y = 0;
	cub->vars.draw_end_y = cub->vars.sprite_height / 2 + HEIGHT / 2;
	if (cub->vars.draw_end_y >= HEIGHT)
		cub->vars.draw_end_y = HEIGHT - 1;
	cub->vars.sprite_width = abs((int)((HEIGHT / cub->vars.transform_y)));
	cub->vars.draw_start_x = -cub->vars.sprite_width
		/ 2 + cub->vars.sprite_screen_x;
	if (cub->vars.draw_start_x < 0)
		cub->vars.draw_start_x = 0;
	cub->vars.draw_end_x = cub->vars.sprite_width
		/ 2 + cub->vars.sprite_screen_x;
	if (cub->vars.draw_end_x >= WIDTH)
		cub->vars.draw_end_x = WIDTH - 1;
	*stripe = cub->vars.draw_start_x - 1;
}

void	put_sprite_pixel(t_cub *cub, t_sprite *sprite, int stripe, int y)
{
	double	d;

	cub->vars.elem.colors.pixel = &sprite->text->pixels[(cub->vars.elem.tex_y
			* sprite->text->width + cub->vars.elem.tex_x) * 4];
	cub->vars.elem.colors.red = cub->vars.elem.colors.pixel[0];
	cub->vars.elem.colors.green = cub->vars.elem.colors.pixel[1];
	cub->vars.elem.colors.blue = cub->vars.elem.colors.pixel[2];
	cub->vars.elem.colors.alpha = cub->vars.elem.colors.pixel[3];
	d = sqrt((cub->vars.sprite_x * cub->vars.sprite_x)
			+ (cub->vars.sprite_y * cub->vars.sprite_y));
	cub->vars.elem.color = get_color_fog(cub->vars.elem.colors.pixel, d);
	if (cub->vars.elem.colors.pixel[3] > 0)
		mlx_put_pixel(cub->img, stripe, y, cub->vars.elem.color);
}

void	draw_crosshair(t_cub *cub)
{
	int	size;
	int	i;
	int	j;

	i = -1;
	size = 5;
	while (i <= 1)
	{
		j = -size;
		while (j <= size)
		{
			mlx_put_pixel(cub->img, WIDTH / 2 + i, HEIGHT / 2 + j, 0xFFFFFFFF);
			mlx_put_pixel(cub->img, WIDTH / 2 + j, HEIGHT / 2 + i, 0xFFFFFFFF);
			j++;
		}
		i++;
	}
}
