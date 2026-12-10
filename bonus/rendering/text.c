/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   text.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 19:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

static void	fill_block(mlx_image_t *img, t_vect_int p, int s, uint32_t c)
{
	int	i;
	int	j;

	j = 0;
	while (j < s)
	{
		i = 0;
		while (i < s)
		{
			mlx_put_pixel(img, p.x + i, p.y + j, c);
			i++;
		}
		j++;
	}
}

static void	stamp_text(mlx_image_t *img, mlx_image_t *raw, t_text *t, int off)
{
	uint32_t	c;
	uint32_t	x;
	uint32_t	y;
	t_vect_int	p;

	c = t->color;
	if (off)
		c = 0x000000D0;
	y = 0;
	while (y < raw->height)
	{
		x = 0;
		while (x < raw->width)
		{
			if (raw->pixels[(y * raw->width + x) * 4 + 3] > 90)
			{
				p.x = x * t->scale + off;
				p.y = y * t->scale + off;
				fill_block(img, p, t->scale, c);
			}
			x++;
		}
		y++;
	}
}

static mlx_image_t	*build_text(t_cub *cub, t_text *t)
{
	mlx_image_t	*raw;
	mlx_image_t	*img;
	int			x;

	raw = mlx_put_string(cub->mlx, t->buf, 0, 0);
	if (!raw)
		ft_error(cub, 1);
	img = mlx_new_image(cub->mlx, raw->width * t->scale + t->scale,
			raw->height * t->scale + t->scale);
	if (!img)
		ft_error(cub, 1);
	stamp_text(img, raw, t, t->scale);
	stamp_text(img, raw, t, 0);
	mlx_delete_image(cub->mlx, raw);
	x = t->x;
	if (t->align == 1)
		x -= (int)img->width / 2;
	else if (t->align == 2)
		x -= (int)img->width;
	if (mlx_image_to_window(cub->mlx, img, x, t->y) < 0)
		ft_error(cub, 1);
	return (img);
}

void	set_text(t_cub *cub, int id, char *str)
{
	t_text	*t;

	t = &cub->texts[id];
	if (!ft_strcmp(str, t->buf))
		return ;
	if (t->img)
		mlx_delete_image(cub->mlx, t->img);
	t->img = NULL;
	str_copy(t->buf, str, TEXT_LEN);
	if (str[0])
		t->img = build_text(cub, t);
}

void	show_msg(t_cub *cub, char *str)
{
	set_text(cub, T_MSG, str);
	cub->msg_timer = MSG_TIME;
}
