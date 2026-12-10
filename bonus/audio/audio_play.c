/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_play.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 23:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 23:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/audio_bonus.h"

/* Repeated sounds get a small random pitch change so they don't sound
 * like the same recording every time. */
static float	pitch_jitter(t_sound id)
{
	if (id == SND_SHOT || id == SND_KNIFE || id == SND_HIT
		|| id == SND_HURT || id == SND_ALERT || id == SND_DOOR)
		return (0.95f + (rand() % 1000) / 10000.0f);
	return (1.0f);
}

static void	send(t_cub *cub, t_cmd c)
{
	t_audio			*a;
	unsigned int	h;
	unsigned int	t;

	a = cub->audio;
	if (!a || atomic_load(&a->muted) || (c.vl < 0.01f && c.vr < 0.01f))
		return ;
	h = atomic_load_explicit(&a->head, memory_order_relaxed);
	t = atomic_load_explicit(&a->tail, memory_order_acquire);
	if (h - t >= QUEUE_SIZE)
		return ;
	c.rate *= pitch_jitter(c.id);
	a->queue[h % QUEUE_SIZE] = c;
	atomic_store_explicit(&a->head, h + 1, memory_order_release);
}

void	sound_play(t_cub *cub, t_sound id, float vol)
{
	send(cub, (t_cmd){id, 1.0f, vol, vol});
}

/* A sound placed in the world: quieter with distance and panned to the
 * side it comes from (plan points to the right of the view). */
static void	play_at(t_cub *cub, t_cmd c, t_vector pos)
{
	t_vector	d;
	double		dist;
	double		pan;
	double		gain;
	double		plan_len;

	d.x = pos.x - cub->player.pos.x;
	d.y = pos.y - cub->player.pos.y;
	dist = hypot(d.x, d.y);
	gain = c.vl / (1.0 + 0.07 * dist * dist);
	pan = 0;
	plan_len = hypot(cub->player.plan.x, cub->player.plan.y);
	if (dist > 0.3 && plan_len > 0)
		pan = (d.x * cub->player.plan.x + d.y * cub->player.plan.y)
			/ (dist * plan_len) * 0.8;
	c.vl = gain * sqrt(1 - pan);
	c.vr = gain * sqrt(1 + pan);
	send(cub, c);
}

void	sound_at(t_cub *cub, t_sound id, t_vector pos, float vol)
{
	play_at(cub, (t_cmd){id, 1.0f, vol, vol}, pos);
}

/* Fast enemies sound higher, tanks deeper. */
void	sound_enemy(t_cub *cub, t_sprite *s, t_sound id, float vol)
{
	float	rate;

	rate = 1.0f;
	if (s->kind == KIND_FAST)
		rate = 1.3f;
	else if (s->kind == KIND_TANK)
		rate = 0.72f;
	play_at(cub, (t_cmd){id, rate, vol, vol}, s->pos);
}

void	sound_keys(t_cub *cub)
{
	t_audio	*a;

	if (!key_pressed(cub, MLX_KEY_M, &cub->m_prev))
		return ;
	a = cub->audio;
	if (!a)
	{
		show_msg(cub, "NO AUDIO DEVICE");
		return ;
	}
	atomic_store(&a->muted, !atomic_load(&a->muted));
	if (atomic_load(&a->muted))
		show_msg(cub, "SOUND OFF");
	else
		show_msg(cub, "SOUND ON");
}
