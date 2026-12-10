/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 23:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 23:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef AUDIO_BONUS_H
# define AUDIO_BONUS_H

# include "cub3D_bonus.h"
# include <stdatomic.h>
# include <stdint.h>
# include "../libs/miniaudio/ma_config.h"
# include "../libs/miniaudio/miniaudio.h"

# define SR 44100.0
# define MAX_VOICES 32
# define QUEUE_SIZE 64
# define MASTER_VOLUME 0.7f

typedef enum e_wave
{
	W_SINE,
	W_TRI,
	W_SQUARE,
	W_SAW,
}	t_wave;

/* One note added on top of a buffer: start and length in seconds,
 * decay is the speed of the exponential fade. */
typedef struct s_tone
{
	double	start;
	double	dur;
	double	freq;
	float	amp;
	double	decay;
	t_wave	wave;
}	t_tone;

typedef struct s_voice
{
	int		active;
	int		id;
	double	pos;
	float	rate;
	float	vl;
	float	vr;
}	t_voice;

typedef struct s_cmd
{
	int		id;
	float	rate;
	float	vl;
	float	vr;
}	t_cmd;

/* The game thread pushes play commands into a lock-free queue (single
 * producer, single consumer); the audio thread drains it and mixes. */
typedef struct s_audio
{
	ma_device		device;
	float			*snd[SND_COUNT];
	int				len[SND_COUNT];
	t_voice			voices[MAX_VOICES];
	t_cmd			queue[QUEUE_SIZE];
	atomic_uint		head;
	atomic_uint		tail;
	atomic_int		muted;
}	t_audio;

/* synth_utils.c */
float	*snd_buf(double secs, int *len);
float	noise(uint32_t *seed);
float	lp(float *z, float in, double fc);
float	lp_noise(float *z, uint32_t *seed, double fc);
double	wave(double phase, t_wave type);
void	add_tone(float *b, int len, t_tone t);
void	normalize(float *b, int len, float peak);
void	lowpass_buf(float *b, int len, double fc);

/* synth_*.c: one generator per sound */
float	*synth_shot(int *len);
float	*synth_knife(int *len);
float	*synth_empty(int *len);
float	*synth_reload(int *len);
void	metal_click(float *b, int len, double start, float amp);
float	*synth_hit(int *len);
float	*synth_enemy_die(int *len);
float	*synth_windup(int *len);
float	*synth_alert(int *len);
float	*synth_hurt(int *len);
float	*synth_door(int *len);
float	*synth_pick_health(int *len);
float	*synth_pick_ammo(int *len);
float	*synth_secret(int *len);
float	*synth_clear(int *len);
float	*synth_death(int *len);
float	*synth_sound(int id, int *len);

#endif
