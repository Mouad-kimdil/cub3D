/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   synth_music.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 23:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 23:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/audio_bonus.h"

/* Stage clear: a quick rising run, then a held major chord. */
float	*synth_clear(int *len)
{
	float			*b;
	const double	run[4] = {523.25, 659.25, 783.99, 1046.5};
	const double	chord[3] = {1046.5, 1318.5, 1568.0};
	int				i;

	b = snd_buf(1.5, len);
	if (!b)
		return (NULL);
	i = -1;
	while (++i < 4)
	{
		add_tone(b, *len, (t_tone){i * 0.12, 0.13, run[i], 0.7f, 6, W_TRI});
		add_tone(b, *len, (t_tone){i * 0.12, 0.13, run[i], 0.2f, 6, W_SQUARE});
	}
	i = -1;
	while (++i < 3)
	{
		add_tone(b, *len, (t_tone){0.5, 0.95, chord[i], 0.6f, 2.5, W_TRI});
		add_tone(b, *len, (t_tone){0.5, 0.95, chord[i], 0.12f, 3, W_SQUARE});
	}
	lowpass_buf(b, *len, 5000);
	normalize(b, *len, 0.55f);
	return (b);
}

/* Player death: three falling notes and a long low note. */
float	*synth_death(int *len)
{
	float			*b;
	const double	notes[3] = {392.0, 329.63, 261.63};
	int				i;

	b = snd_buf(1.8, len);
	if (!b)
		return (NULL);
	i = -1;
	while (++i < 3)
	{
		add_tone(b, *len, (t_tone){i * 0.25, 0.25, notes[i], 0.8f, 3, W_TRI});
		add_tone(b, *len, (t_tone){i * 0.25, 0.25, notes[i], 0.3f, 3, W_SAW});
	}
	add_tone(b, *len, (t_tone){0.75, 1.05, 130.81, 0.9f, 2.2, W_TRI});
	add_tone(b, *len, (t_tone){0.75, 1.05, 130.81, 0.5f, 2.2, W_SAW});
	add_tone(b, *len, (t_tone){0.75, 1.05, 65.41, 0.6f, 2.0, W_SINE});
	lowpass_buf(b, *len, 1500);
	normalize(b, *len, 0.55f);
	return (b);
}
