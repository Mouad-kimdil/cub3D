/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   synth_world.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 23:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 23:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/audio_bonus.h"

#define DOOR_MOVE 0.48

/* Door: a motor hum over a low rumble for as long as the door slides
 * (about 0.48 s), then a clunk when it stops. */
float	*synth_door(int *len)
{
	float		*b;
	float		z[2];
	uint32_t	seed;
	double		t;
	int			i;

	b = snd_buf(DOOR_MOVE + 0.2, len);
	if (!b)
		return (NULL);
	z[0] = 0;
	z[1] = 0;
	seed = 0x3C6EF372;
	i = -1;
	while (++i < *len)
	{
		t = i / SR;
		b[i] = (0.5f * lp_noise(&z[0], &seed, 220) + 0.35f * lp(&z[1],
					(float)wave(fmod(55 * t, 1), W_SAW), 400)
				* (float)(0.7 + 0.3 * sin(2 * M_PI * 16 * t)))
			* (float)(fmin(1, t / 0.03) * fmax(0, fmin(1,
						(DOOR_MOVE + 0.02 - t) / 0.05)));
		if (t > DOOR_MOVE - 0.01)
			b[i] += (float)(sin(2 * M_PI * 75 * (t - DOOR_MOVE + 0.01))
					* exp(-(t - DOOR_MOVE + 0.01) * 22));
	}
	metal_click(b, *len, DOOR_MOVE - 0.01, 0.25f);
	normalize(b, *len, 0.55f);
	return (b);
}

/* Health: a bright rising arpeggio. */
float	*synth_pick_health(int *len)
{
	float	*b;

	b = snd_buf(0.45, len);
	if (!b)
		return (NULL);
	add_tone(b, *len, (t_tone){0.00, 0.12, 523.25, 1, 12, W_TRI});
	add_tone(b, *len, (t_tone){0.06, 0.12, 659.25, 1, 12, W_TRI});
	add_tone(b, *len, (t_tone){0.12, 0.12, 783.99, 1, 12, W_TRI});
	add_tone(b, *len, (t_tone){0.18, 0.26, 1046.5, 1, 9, W_TRI});
	add_tone(b, *len, (t_tone){0.18, 0.26, 2093.0, 0.2f, 12, W_SINE});
	normalize(b, *len, 0.45f);
	return (b);
}

/* Ammo: a metal click and two quick notes. */
float	*synth_pick_ammo(int *len)
{
	float	*b;

	b = snd_buf(0.3, len);
	if (!b)
		return (NULL);
	metal_click(b, *len, 0, 0.8f);
	add_tone(b, *len, (t_tone){0.05, 0.07, 880.0, 0.8f, 14, W_TRI});
	add_tone(b, *len, (t_tone){0.11, 0.16, 1318.5, 0.8f, 14, W_TRI});
	add_tone(b, *len, (t_tone){0.11, 0.16, 1318.5, 0.12f, 18, W_SQUARE});
	normalize(b, *len, 0.45f);
	return (b);
}

/* Secret: a four-note jingle with a soft echo. */
float	*synth_secret(int *len)
{
	float			*b;
	const double	notes[4] = {783.99, 1046.5, 1318.5, 1568.0};
	int				i;

	b = snd_buf(1.0, len);
	if (!b)
		return (NULL);
	i = -1;
	while (++i < 4)
	{
		add_tone(b, *len, (t_tone){i * 0.09, 0.12 + 0.33 * (i == 3),
			notes[i], 1, 4 + 8 * (i < 3), W_TRI});
		add_tone(b, *len, (t_tone){i * 0.09 + 0.13, 0.12 + 0.33 * (i == 3),
			notes[i], 0.35f, 4 + 8 * (i < 3), W_TRI});
	}
	normalize(b, *len, 0.5f);
	return (b);
}

/* Every sound ends with a 5 ms fade so it never stops with a click. */
static void	fade_end(float *b, int len)
{
	int	n;
	int	i;

	n = (int)(SR * 0.005);
	if (n > len)
		n = len;
	i = 0;
	while (i < n)
	{
		b[len - 1 - i] *= (float)i / n;
		i++;
	}
}

float	*synth_sound(int id, int *len)
{
	float			*b;
	static float	*(*gen[SND_COUNT])(int *) = {
	[SND_SHOT] = synth_shot, [SND_KNIFE] = synth_knife,
	[SND_EMPTY] = synth_empty, [SND_RELOAD] = synth_reload,
	[SND_HIT] = synth_hit, [SND_ENEMY_DIE] = synth_enemy_die,
	[SND_WINDUP] = synth_windup, [SND_ALERT] = synth_alert,
	[SND_HURT] = synth_hurt, [SND_DOOR] = synth_door,
	[SND_PICK_HEALTH] = synth_pick_health, [SND_PICK_AMMO] = synth_pick_ammo,
	[SND_SECRET] = synth_secret, [SND_CLEAR] = synth_clear,
	[SND_DEATH] = synth_death};

	if (id < 0 || id >= SND_COUNT || !gen[id])
		return (NULL);
	b = gen[id](len);
	if (b)
		fade_end(b, *len);
	return (b);
}
