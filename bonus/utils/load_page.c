/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_page.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/24 01:03:16 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/24 01:03:19 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

static void	draw_progress(t_cub *cub, int loaded)
{
	t_rect	r;
	int		total;

	total = cub->game.total;
	if (total <= 0)
		total = 1;
	r = rect((int)(LB_X0 * WIDTH) + 3, (int)(LB_Y0 * HEIGHT) + 3, 0,
			(int)((LB_Y1 - LB_Y0) * HEIGHT) - 6);
	r.w = (int)(((LB_X1 - LB_X0) * WIDTH - 6) * loaded / total);
	if (r.w <= 4)
		return ;
	draw_rect(cub, r, 0xF5F5F5FF);
	draw_rect(cub, rect(r.x + r.w - 3, r.y, 3, r.h), 0x3AD6F2FF);
	draw_rect(cub, rect(r.x, r.y + r.h - 2, r.w, 2), 0xE8344EFF);
}

static void	intro_text(t_cub *cub, int loaded)
{
	char	buf[TEXT_LEN];

	buf[0] = '\0';
	if (cub->state == STATE_LOADING)
	{
		num_add(buf, loaded * 100 / cub->game.total);
		str_add(buf, "%");
	}
	else if ((int)(cub->time * 2.5) % 2 == 0)
		str_add(buf, "PRESS ENTER TO START");
	set_text(cub, T_SUB, buf);
}

void	start_game(t_cub *cub)
{
	join_loaders(cub);
	set_text(cub, T_SUB, "");
	cub->state = STATE_RUNNING;
	cub->fade = 1.0;
	cub->mouse_init = 0;
}

void	intro_frame(t_cub *cub)
{
	int	loaded;
	int	done;

	pthread_mutex_lock(&cub->game.load_mutex);
	loaded = cub->game.loaded;
	done = cub->game.loading_complete;
	pthread_mutex_unlock(&cub->game.load_mutex);
	if (done && cub->state == STATE_LOADING)
		cub->state = STATE_READY;
	rays_clear(cub->doors);
	raycast(cub);
	dim_screen(cub, 80);
	blit_overlay(cub, cub->game.tex, 0, 0);
	draw_progress(cub, loaded);
	intro_text(cub, loaded);
	if (cub->state == STATE_READY
		&& key_pressed(cub, MLX_KEY_ENTER, &cub->enter_prev))
		start_game(cub);
}
