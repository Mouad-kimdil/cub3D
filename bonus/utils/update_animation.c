/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_animation.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:02:33 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:21:15 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

static mlx_texture_t	*tick_shot(t_cub *cub)
{
	t_shot	*s;
	int		done;

	s = &cub->shot[cub->sp - 1];
	done = anim_tick(&s->current_frame, &s->timer, s->num_of_frames,
			cub->dt);
	if (!s->impact && s->current_frame >= s->num_of_frames / 2)
	{
		s->impact = 1;
		shoot(cub);
	}
	if (done)
		s->check = 0;
	return (s->frames[s->current_frame]);
}

static mlx_texture_t	*tick_reload(t_cub *cub)
{
	t_reload	*r;

	r = &cub->reload;
	if (anim_tick(&r->current_frame, &r->timer, r->num_of_frames, cub->dt))
		r->check = 0;
	return (r->frames[r->current_frame]);
}

static mlx_texture_t	*tick_move(t_cub *cub)
{
	t_move	*m;

	m = &cub->move[cub->val];
	if (anim_tick(&m->current_frame, &m->timer, m->num_of_frames, cub->dt))
		m->tr = 0;
	return (m->frames[m->current_frame]);
}

static mlx_texture_t	*tick_idle(t_cub *cub)
{
	t_weapon	*w;

	w = &cub->weapon[cub->sp - 1];
	if (anim_tick(&w->current_frame, &w->frame_timer, w->num_of_frames,
			cub->dt * ANIM_FRAME / FRAME_DURATION))
		cub->hands[cub->sp - 1].tr = 0;
	return (w->frames[w->current_frame]);
}

void	update_weapon_anim(t_cub *cub)
{
	if (cub->reload.check)
		cub->weapon_tex = tick_reload(cub);
	else if (cub->sp == 1 && cub->shot[0].check)
		cub->weapon_tex = tick_knife(cub);
	else if (cub->shot[cub->sp - 1].check)
		cub->weapon_tex = tick_shot(cub);
	else if (cub->move[cub->val].tr)
		cub->weapon_tex = tick_move(cub);
	else if (cub->hands[cub->sp - 1].tr == 0)
		cub->weapon_tex = cub->hands[cub->sp - 1].tex;
	else
		cub->weapon_tex = tick_idle(cub);
}
