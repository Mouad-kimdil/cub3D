/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 23:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 23:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/audio_bonus.h"

/* Starts a voice for every queued command. When all voices are busy the
 * one closest to its end is replaced. */
static void	drain_queue(t_audio *a)
{
	unsigned int	t;
	unsigned int	h;
	t_voice			*v;
	int				i;

	t = atomic_load_explicit(&a->tail, memory_order_relaxed);
	h = atomic_load_explicit(&a->head, memory_order_acquire);
	while (t != h)
	{
		v = &a->voices[0];
		i = 0;
		while (++i < MAX_VOICES && v->active)
			if (!a->voices[i].active || a->voices[i].pos / a->len[a->voices[i]
					.id] > v->pos / a->len[v->id])
				v = &a->voices[i];
		v->active = 1;
		v->id = a->queue[t % QUEUE_SIZE].id;
		v->rate = a->queue[t % QUEUE_SIZE].rate;
		v->vl = a->queue[t % QUEUE_SIZE].vl;
		v->vr = a->queue[t % QUEUE_SIZE].vr;
		v->pos = 0;
		t++;
	}
	atomic_store_explicit(&a->tail, t, memory_order_release);
}

static void	mix_voice(t_audio *a, t_voice *v, float *out, ma_uint32 frames)
{
	const float	*b;
	ma_uint32	f;
	int			idx;
	float		s;

	b = a->snd[v->id];
	f = 0;
	while (f < frames)
	{
		idx = (int)v->pos;
		if (idx + 1 >= a->len[v->id])
		{
			v->active = 0;
			return ;
		}
		s = b[idx] + (b[idx + 1] - b[idx]) * (float)(v->pos - idx);
		out[f * 2] += s * v->vl;
		out[f * 2 + 1] += s * v->vr;
		v->pos += v->rate;
		f++;
	}
}

/* Runs on the audio thread. Loud moments (many shots at once) are bent
 * smoothly instead of clipping hard. */
static void	data_cb(ma_device *dev, void *output, const void *input,
		ma_uint32 frames)
{
	t_audio		*a;
	float		*out;
	ma_uint32	i;
	float		x;

	(void)input;
	a = dev->pUserData;
	out = output;
	drain_queue(a);
	i = 0;
	while (i < MAX_VOICES)
	{
		if (a->voices[i].active && atomic_load(&a->muted))
			a->voices[i].active = 0;
		if (a->voices[i].active)
			mix_voice(a, &a->voices[i], out, frames);
		i++;
	}
	i = 0;
	while (i < frames * 2)
	{
		x = out[i] * MASTER_VOLUME;
		if (x > 1)
			x = 1;
		if (x < -1)
			x = -1;
		out[i++] = 1.5f * x - 0.5f * x * x * x;
	}
}

static int	open_device(t_audio *a)
{
	ma_device_config	config;

	config = ma_device_config_init(ma_device_type_playback);
	config.playback.format = ma_format_f32;
	config.playback.channels = 2;
	config.sampleRate = (ma_uint32)SR;
	config.dataCallback = data_cb;
	config.pUserData = a;
	if (ma_device_init(NULL, &config, &a->device) != MA_SUCCESS)
		return (0);
	if (ma_device_start(&a->device) != MA_SUCCESS)
	{
		ma_device_uninit(&a->device);
		return (0);
	}
	return (1);
}

/* All sounds are generated here, in memory: there are no sound files.
 * Without an audio device the game simply runs silent. */
void	sound_init(t_cub *cub)
{
	t_audio	*a;
	int		i;

	a = calloc(1, sizeof(t_audio));
	if (!a)
		return ;
	i = -1;
	while (++i < SND_COUNT)
	{
		a->snd[i] = synth_sound(i, &a->len[i]);
		if (!a->snd[i])
			break ;
	}
	if (i < SND_COUNT || !open_device(a))
	{
		while (--i >= 0)
			free(a->snd[i]);
		free(a);
		ft_putstr_fd("Warning: no audio, playing without sound\n", 2);
		return ;
	}
	cub->audio = a;
}

void	sound_free(t_cub *cub)
{
	t_audio	*a;
	int		i;

	a = cub->audio;
	if (!a)
		return ;
	cub->audio = NULL;
	ma_device_uninit(&a->device);
	i = 0;
	while (i < SND_COUNT)
		free(a->snd[i++]);
	free(a);
}
