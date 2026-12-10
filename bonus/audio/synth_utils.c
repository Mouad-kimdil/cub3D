/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   synth_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 23:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 23:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/audio_bonus.h"

/* One extra zeroed sample at the end lets the mixer interpolate safely. */
float	*snd_buf(double secs, int *len)
{
	*len = (int)(secs * SR);
	return (calloc(*len + 1, sizeof(float)));
}

float	noise(uint32_t *seed)
{
	*seed ^= *seed << 13;
	*seed ^= *seed >> 17;
	*seed ^= *seed << 5;
	return ((float)(*seed / 4294967295.0) * 2.0f - 1.0f);
}

/* One-pole low-pass filter: keeps what is below fc (Hz). */
float	lp(float *z, float in, double fc)
{
	double	a;

	a = 1.0 - exp(-2.0 * M_PI * fc / SR);
	*z += (float)(a * (in - *z));
	return (*z);
}

/* Filtered noise, scaled back up so it stays about as loud as raw noise
 * whatever the cutoff (filtering removes energy). */
float	lp_noise(float *z, uint32_t *seed, double fc)
{
	double	a;

	a = 1.0 - exp(-2.0 * M_PI * fc / SR);
	return (lp(z, noise(seed), fc) * (float)sqrt((2.0 - a) / a));
}

/* phase is in cycles (0..1). */
double	wave(double phase, t_wave type)
{
	if (type == W_TRI)
		return (4.0 * fabs(phase - 0.5) - 1.0);
	if (type == W_SQUARE)
	{
		if (phase < 0.5)
			return (1.0);
		return (-1.0);
	}
	if (type == W_SAW)
		return (2.0 * phase - 1.0);
	return (sin(2.0 * M_PI * phase));
}

void	add_tone(float *b, int len, t_tone t)
{
	int		i0;
	int		n;
	int		i;
	double	ph;
	double	env;

	i0 = (int)(t.start * SR);
	n = (int)(t.dur * SR);
	ph = 0;
	i = 0;
	while (i < n && i0 + i < len)
	{
		env = fmin(1.0, i / (SR * 0.004)) * exp(-i / SR * t.decay);
		if (n - i < SR * 0.01)
			env *= (n - i) / (SR * 0.01);
		b[i0 + i] += (float)(t.amp * env * wave(ph, t.wave));
		ph += t.freq / SR;
		ph -= floor(ph);
		i++;
	}
}

void	normalize(float *b, int len, float peak)
{
	float	m;
	int		i;

	m = 0;
	i = 0;
	while (i < len)
	{
		if (fabsf(b[i]) > m)
			m = fabsf(b[i]);
		i++;
	}
	if (m <= 0)
		return ;
	i = 0;
	while (i < len)
		b[i++] *= peak / m;
}

void	lowpass_buf(float *b, int len, double fc)
{
	float	z;
	int		i;

	z = 0;
	i = 0;
	while (i < len)
	{
		b[i] = lp(&z, b[i], fc);
		i++;
	}
}
