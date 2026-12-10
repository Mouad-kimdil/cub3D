/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   text_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 19:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	str_copy(char *dst, char *src, int size)
{
	int	i;

	i = 0;
	while (src[i] && i < size - 1)
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
}

void	str_add(char *dst, char *src)
{
	int	len;

	len = ft_strlen(dst);
	str_copy(dst + len, src, TEXT_LEN - len);
}

void	num_add(char *dst, int n)
{
	char	tmp[12];
	int		i;
	long	v;

	v = n;
	if (v < 0)
		v = -v;
	i = 11;
	tmp[i] = '\0';
	while (v > 0 || i == 11)
	{
		i--;
		tmp[i] = '0' + v % 10;
		v /= 10;
	}
	if (n < 0)
	{
		i--;
		tmp[i] = '-';
	}
	str_add(dst, tmp + i);
}

static void	text_cfg(t_text *t, int x, int y, int scale)
{
	t->img = NULL;
	t->buf[0] = '\0';
	t->x = x;
	t->y = y;
	t->scale = scale;
	t->align = 1;
	t->color = WHITE;
}

void	init_texts(t_cub *cub)
{
	text_cfg(&cub->texts[T_TITLE], WIDTH / 2, HEIGHT / 2 - 95, 4);
	text_cfg(&cub->texts[T_SUB], WIDTH / 2, (int)(LB_Y1 * HEIGHT) + 16, 2);
	text_cfg(&cub->texts[T_HP], 186, HEIGHT - 34, 1);
	cub->texts[T_HP].align = 0;
	text_cfg(&cub->texts[T_AMMO], WIDTH - 16, HEIGHT - 34, 1);
	cub->texts[T_AMMO].align = 2;
	text_cfg(&cub->texts[T_KILLS], WIDTH - 16, 12, 1);
	cub->texts[T_KILLS].align = 2;
	text_cfg(&cub->texts[T_MSG], WIDTH / 2, HEIGHT - 120, 2);
	text_cfg(&cub->texts[T_STATS1], WIDTH / 2, 250, 2);
	text_cfg(&cub->texts[T_STATS2], WIDTH / 2, 292, 2);
	cub->texts[T_STATS1].color = 0xD8E6F0FF;
	cub->texts[T_STATS2].color = 0xD8E6F0FF;
	cub->texts[T_MSG].color = 0xFFE08AFF;
}
