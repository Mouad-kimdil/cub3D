/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   synth_weapon.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 23:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 23:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/audio_bonus.h"

/* Pistol: a bright crack that darkens fast, a falling low thump for the
 * body and a short rumble for the room. */
float	*synth_shot(int *len)
{
	float		*b;
	float		z[2];
	uint32_t	seed;
	double		ph;
	int			i;

	b = snd_buf(0.45, len);
	if (!b)
		return (NULL);
	z[0] = 0;
	z[1] = 0;
	seed = 0x9E3779B9;
	ph = 0;
	i = -1;
	while (++i < *len)
	{
		ph += (45.0 + 110.0 * exp(-i / SR * 14)) / SR;
		b[i] = 0.55f * lp_noise(&z[0], &seed, 600 + 5400 * exp(-i / SR * 18))
			* (float)exp(-i / SR * 22)
			+ 0.9f * (float)(sin(2 * M_PI * ph) * exp(-i / SR * 12))
			+ 0.18f * lp_noise(&z[1], &seed, 300) * (float)exp(-i / SR * 7);
		if (i < SR * 0.004)
			b[i] += noise(&seed) * (float)(1 - i / (SR * 0.004));
	}
	normalize(b, *len, 0.95f);
	return (b);
}

/* Knife: a whoosh of air, noise through a band filter sweeping down. */
float	*synth_knife(int *len)
{
	float		*b;
	float		st[2];
	uint32_t	seed;
	double		t;
	double		f;

	b = snd_buf(0.24, len);
	if (!b)
		return (NULL);
	st[0] = 0;
	st[1] = 0;
	seed = 0x1234567;
	t = -1;
	while (++t < *len)
	{
		f = 2 * sin(M_PI * (700 + 3500 * exp(-t / SR * 9)) / SR);
		st[0] += (float)f * st[1];
		st[1] += (float)f * (noise(&seed) - st[0] - 0.6f * st[1]);
		if (t / SR < 0.07)
			b[(int)t] = st[1] * (float)pow(t / SR / 0.07, 2);
		else
			b[(int)t] = st[1] * (float)exp(-(t / SR - 0.07) * 16);
	}
	normalize(b, *len, 0.6f);
	return (b);
}

/* Trigger pulled on an empty gun: a dry click. */
float	*synth_empty(int *len)
{
	float		*b;
	uint32_t	seed;
	double		t;
	int			i;

	b = snd_buf(0.08, len);
	if (!b)
		return (NULL);
	seed = 0xBEEF;
	i = -1;
	while (++i < *len)
	{
		t = i / SR;
		b[i] = (float)(noise(&seed) * exp(-t * 900) * 0.8
				+ sin(2 * M_PI * 2100 * t) * exp(-t * 90) * 0.5
				+ sin(2 * M_PI * 3400 * t) * exp(-t * 140) * 0.3);
	}
	normalize(b, *len, 0.4f);
	return (b);
}

/* A metal part snapping in place: a few out-of-tune ringing tones. */
void	metal_click(float *b, int len, double start, float amp)
{
	uint32_t	seed;
	double		t;
	int			i;
	int			i0;

	seed = 0xC0FFEE;
	i0 = (int)(start * SR);
	i = -1;
	while (++i < SR * 0.09 && i0 + i < len)
	{
		t = i / SR;
		b[i0 + i] += amp * (float)(noise(&seed) * exp(-t * 500) * 0.7
				+ (sin(2 * M_PI * 1240 * t) + 0.6 * sin(2 * M_PI * 2650 * t)
					+ 0.4 * sin(2 * M_PI * 4130 * t)) * exp(-t * 55) * 0.5);
	}
}

/* Magazine out, magazine in. */
float	*synth_reload(int *len)
{
	float	*b;

	b = snd_buf(0.5, len);
	if (!b)
		return (NULL);
	metal_click(b, *len, 0.02, 0.6f);
	metal_click(b, *len, 0.34, 1.0f);
	normalize(b, *len, 0.5f);
	return (b);
}
