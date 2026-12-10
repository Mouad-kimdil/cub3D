/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   synth_enemy.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 23:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 23:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/audio_bonus.h"

/* Bullet or blade landing: a short falling punch. */
float	*synth_hit(int *len)
{
	float		*b;
	float		z;
	uint32_t	seed;
	double		ph;
	int			i;

	b = snd_buf(0.2, len);
	if (!b)
		return (NULL);
	z = 0;
	seed = 0xABCDEF;
	ph = 0;
	i = -1;
	while (++i < *len)
	{
		ph += (70 + 180 * exp(-i / SR * 18)) / SR;
		b[i] = (float)(sin(2 * M_PI * ph) * exp(-i / SR * 20))
			+ 0.35f * lp_noise(&z, &seed, 1200) * (float)exp(-i / SR * 45);
		if (i < SR * 0.003)
			b[i] += 0.6f * noise(&seed);
	}
	normalize(b, *len, 0.75f);
	return (b);
}

/* A falling, wobbling buzz that fades out. */
float	*synth_enemy_die(int *len)
{
	float		*b;
	float		z[2];
	uint32_t	seed;
	double		ph;
	double		t;
	int			i;

	b = snd_buf(0.7, len);
	if (!b)
		return (NULL);
	z[0] = 0;
	z[1] = 0;
	seed = 0x51F15E;
	ph = 0;
	i = -1;
	while (++i < *len)
	{
		t = i / SR;
		ph += (60 + 260 * exp(-t * 3)) * (1 + 0.04 * sin(2 * M_PI * 7 * t)) / SR;
		ph -= floor(ph);
		b[i] = (lp(&z[0], (float)wave(ph, W_SAW),
					200 + 1800 * exp(-t * 2))
				+ 0.25f * lp_noise(&z[1], &seed, 900))
			* (float)(fmin(1, t / 0.02) * pow(1 - t / 0.7, 1.5));
	}
	normalize(b, *len, 0.6f);
	return (b);
}

/* Attack warning: a rising, trembling tone as long as the wind-up. */
float	*synth_windup(int *len)
{
	float	*b;
	float	z;
	double	ph;
	double	t;
	int		i;

	b = snd_buf(ENEMY_WINDUP + 0.02, len);
	if (!b)
		return (NULL);
	z = 0;
	ph = 0;
	i = -1;
	while (++i < *len)
	{
		t = i / SR;
		ph += 160 * pow(3.2, t / ENEMY_WINDUP) / SR;
		ph -= floor(ph);
		b[i] = lp(&z, (float)wave(ph, W_SQUARE), 2200)
			* (float)((0.75 + 0.25 * sin(2 * M_PI * 30 * t))
				* (0.25 + 0.75 * t / ENEMY_WINDUP));
		if (*len - i < SR * 0.015)
			b[i] *= (float)((*len - i) / (SR * 0.015));
	}
	normalize(b, *len, 0.35f);
	return (b);
}

/* Enemy spots the player: a low growl (frequency modulation + breath). */
float	*synth_alert(int *len)
{
	float		*b;
	float		z;
	uint32_t	seed;
	double		t;
	int			i;

	b = snd_buf(0.5, len);
	if (!b)
		return (NULL);
	z = 0;
	seed = 0x6A09E667;
	i = -1;
	while (++i < *len)
	{
		t = i / SR;
		b[i] = (float)((sin(2 * M_PI * 95 * t * (1 + 0.08 * sin(2 * M_PI * 3
							* t)) + 3 * exp(-t * 3) * sin(2 * M_PI * 41 * t))
					+ 0.4 * lp_noise(&z, &seed, 500))
				* fmin(1, t / 0.04) * exp(-fmax(0, t - 0.04) * 5));
	}
	normalize(b, *len, 0.55f);
	return (b);
}

/* Player takes a hit: a heavy thud with a short rough grunt. */
float	*synth_hurt(int *len)
{
	float		*b;
	float		z[2];
	uint32_t	seed;
	double		ph[2];
	double		t;
	int			i;

	b = snd_buf(0.3, len);
	if (!b)
		return (NULL);
	z[0] = 0;
	z[1] = 0;
	seed = 0xBB67AE85;
	ph[0] = 0;
	ph[1] = 0;
	i = -1;
	while (++i < *len)
	{
		t = i / SR;
		ph[0] += 90 * exp(-t * 3) / SR;
		ph[1] += (120 - 160 * t) / SR;
		ph[1] -= floor(ph[1]);
		b[i] = (float)(sin(2 * M_PI * ph[0]) * exp(-t * 10)
				+ 0.6 * lp(&z[0], (float)wave(ph[1], W_SAW), 700)
				* fmin(1, t / 0.01) * exp(-t * 9))
			+ 0.4f * lp_noise(&z[1], &seed, 600) * (float)exp(-t * 14);
	}
	normalize(b, *len, 0.8f);
	return (b);
}
