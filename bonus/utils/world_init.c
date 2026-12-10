/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   world_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 19:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

static void	init_rows(t_cub *cub)
{
	int	i;

	cub->rows = arr_len(cub->map.map);
	cub->row_len = malloc(sizeof(int) * (cub->rows + 1));
	if (!cub->row_len)
		ft_exit(MALLOC_FAILURE, cub, 1);
	i = 0;
	while (i < cub->rows)
	{
		cub->row_len[i] = ft_strlen(cub->map.map[i]);
		i++;
	}
}

static void	init_tables(t_cub *cub)
{
	int		y;
	double	d;

	y = 0;
	while (y < HEIGHT)
	{
		d = HEIGHT;
		if (2 * y != HEIGHT)
			d = HEIGHT / fabs(2.0 * y - HEIGHT);
		cub->row_dist[y] = d;
		cub->row_shade[y] = fog_shade(d);
		y++;
	}
}

static void	build_vignette(t_cub *cub)
{
	int		i;
	double	dx;
	double	dy;
	double	v;

	cub->vignette = malloc(WIDTH * HEIGHT);
	cub->pix_angle = malloc(WIDTH * HEIGHT);
	if (!cub->vignette || !cub->pix_angle)
		ft_exit(MALLOC_FAILURE, cub, 1);
	i = 0;
	while (i < WIDTH * HEIGHT)
	{
		dx = (i % WIDTH - WIDTH / 2.0) / (WIDTH / 2.0);
		dy = (i / WIDTH - HEIGHT / 2.0) / (HEIGHT / 2.0);
		v = (sqrt(dx * dx + dy * dy) / 1.4142 - 0.25) / 0.75;
		if (v < 0)
			v = 0;
		if (v > 1)
			v = 1;
		cub->vignette[i] = (uint8_t)(255 * (0.2 + 0.8 * v * v));
		cub->pix_angle[i] = (uint8_t)((atan2(dy, dx) + M_PI) / (2 * M_PI) * 255);
		i++;
	}
}

void	init_stage_world(t_cub *cub)
{
	free(cub->row_len);
	free(cub->draw);
	free(cub->pickups);
	init_rows(cub);
	cub->draw = malloc(sizeof(t_draw) * (lst_size(cub->doors)
				+ cub->total_enemies + 1));
	cub->pickups = malloc(sizeof(t_pickup) * (cub->total_enemies + 1));
	if (!cub->draw || !cub->pickups)
		ft_exit(MALLOC_FAILURE, cub, 1);
	ft_memset(cub->pickups, 0, sizeof(t_pickup) * (cub->total_enemies + 1));
	cub->spawn = cub->player;
	cub->map.height = arr_len(cub->map.dup);
}

void	init_world(t_cub *cub)
{
	init_tables(cub);
	build_vignette(cub);
	make_pickup_textures(cub);
	init_stage_world(cub);
	init_texts(cub);
	reset_game(cub);
	cub->state = STATE_LOADING;
}
