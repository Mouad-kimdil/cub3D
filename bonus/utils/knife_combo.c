/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   knife_combo.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 23:30:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 23:30:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

/* The 37 knife frames hold three swings. For each swing:
 * first frame, last frame, frame of the whoosh sound, frame the hit lands.
 *   1: overhead slash, ends with the knife low in the middle
 *   2: sweep to the left, ends with the knife low on the right
 *   3: thrust from the right, ends back in the ready pose */
static const int	g_swing[3][4] = {
{0, 13, 8, 10},
{14, 25, 16, 19},
{26, 36, 26, 27},
};

static void	start_swing(t_cub *cub, int n)
{
	t_shot	*shot;

	shot = &cub->shot[0];
	cub->combo = n;
	shot->check = KNIFE_SWING;
	shot->current_frame = g_swing[n][0];
	shot->timer = 0;
	shot->impact = 0;
}

/* Clicks during a swing are remembered (up to two) and chain the next
 * swings. A click less than COMBO_TIME after a swing ended continues the
 * combo, even while the knife is rising back; a later one starts over. */
void	knife_attack(t_cub *cub, int down, int pressed)
{
	if (cub->shot[0].check == KNIFE_SWING)
	{
		if (pressed && cub->combo_queued < 2)
			cub->combo_queued++;
		return ;
	}
	if (!down || cub->reload.check)
		return ;
	if (cub->time - cub->combo_end <= COMBO_TIME)
		start_swing(cub, (cub->combo + 1) % 3);
	else
		start_swing(cub, 0);
}

static void	end_swing(t_cub *cub)
{
	t_shot	*shot;

	shot = &cub->shot[0];
	cub->combo_end = cub->time;
	if (cub->combo_queued > 0)
	{
		cub->combo_queued--;
		start_swing(cub, (cub->combo + 1) % 3);
	}
	else if (cub->combo == 2)
	{
		shot->check = 0;
		cub->combo_end = -COMBO_TIME - 1;
	}
	else
	{
		shot->check = KNIFE_HOLD;
		cub->combo_timer = KNIFE_HOLD_TIME;
	}
}

static mlx_texture_t	*tick_swing(t_cub *cub)
{
	t_shot		*shot;
	const int	*sw;

	shot = &cub->shot[0];
	sw = g_swing[cub->combo];
	shot->timer += cub->dt;
	while (shot->timer >= ANIM_FRAME && shot->current_frame < sw[1])
	{
		shot->timer -= ANIM_FRAME;
		shot->current_frame++;
	}
	if (!(shot->impact & 1) && shot->current_frame >= sw[2])
	{
		shot->impact |= 1;
		sound_play(cub, SND_KNIFE, 0.8f);
	}
	if (!(shot->impact & 2) && shot->current_frame >= sw[3])
	{
		shot->impact |= 2;
		shoot(cub);
	}
	if (shot->current_frame >= sw[1] && shot->timer >= ANIM_FRAME)
		end_swing(cub);
	return (shot->frames[shot->current_frame]);
}

/* Swing, pause a moment at the bottom, then raise the knife back with the
 * end of the draw animation (frames 15 to 21). */
mlx_texture_t	*tick_knife(t_cub *cub)
{
	t_shot	*shot;

	shot = &cub->shot[0];
	if (shot->check == KNIFE_SWING)
		return (tick_swing(cub));
	if (shot->check == KNIFE_HOLD)
	{
		cub->combo_timer -= cub->dt;
		if (cub->combo_timer > 0)
			return (shot->frames[g_swing[cub->combo][1]]);
		shot->check = KNIFE_RECOVER;
		shot->current_frame = KNIFE_RISE_FIRST;
		shot->timer = 0;
	}
	shot->timer += cub->dt;
	while (shot->timer >= ANIM_FRAME && shot->current_frame < KNIFE_RISE_LAST)
	{
		shot->timer -= ANIM_FRAME;
		shot->current_frame++;
	}
	if (shot->current_frame >= KNIFE_RISE_LAST && shot->timer >= ANIM_FRAME)
	{
		shot->check = 0;
		return (cub->hands[0].tex);
	}
	return (cub->move[0].frames[shot->current_frame]);
}
