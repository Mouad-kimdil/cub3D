/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 19:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

static void	reset_enemy(t_sprite *s)
{
	s->pos = s->spawn;
	s->health = s->max_hp;
	s->windup = 0;
	s->visible = 0;
	s->state = ALIVE;
	s->alert = 0;
	s->moving = 0;
	s->hit_timer = 0;
	s->death_timer = 0;
	s->attack_cd = 0;
}

static void	reset_entities(t_cub *cub)
{
	t_doors	*d;
	int		i;

	d = cub->doors;
	while (d)
	{
		if (d->type == SPRITE)
			reset_enemy(&d->sprite);
		else
		{
			d->state = CLOSE;
			d->height = 1.0;
		}
		if (d->type == HIDDEN)
			d->door = cub->close_hidden_png;
		d->found = 0;
		d = d->next;
	}
	i = 0;
	while (i < cub->total_enemies)
	{
		cub->pickups[i].active = 0;
		i++;
	}
}

static void	reset_weapons(t_cub *cub)
{
	int	i;

	i = 0;
	while (i < 2)
	{
		cub->shot[i].check = 0;
		cub->shot[i].current_frame = cub->shot[i].num_of_frames - 1;
		cub->move[i].tr = 0;
		cub->move[i].current_frame = cub->move[i].num_of_frames - 1;
		cub->hands[i].tr = 0;
		i++;
	}
	cub->reload.check = 0;
	cub->reload.current_frame = cub->reload.num_of_frames - 1;
	cub->reload.reload = MAG_SIZE;
	cub->ammo = START_AMMO;
	cub->sp = 1;
	cub->val = 0;
	cub->weapon_tex = cub->hands[0].tex;
}

void	reset_game(t_cub *cub)
{
	cub->player = cub->spawn;
	cub->hp = MAX_HP;
	cub->kills = 0;
	cub->end_timer = 0;
	cub->hurt = 0;
	cub->hitmark = 0;
	cub->recoil = 0;
	cub->msg_timer = 0;
	cub->fade = 1.0;
	cub->flash = 0;
	cub->hurt_dir = 0;
	cub->stage_time = 0;
	cub->shots = 0;
	cub->combo = 0;
	cub->combo_queued = 0;
	cub->combo_end = -COMBO_TIME - 1;
	cub->hits = 0;
	cub->secrets = 0;
	reset_entities(cub);
	reset_weapons(cub);
	set_text(cub, T_TITLE, "");
	set_text(cub, T_SUB, "");
	set_text(cub, T_MSG, "");
	set_text(cub, T_STATS1, "");
	set_text(cub, T_STATS2, "");
	cub->state = STATE_RUNNING;
}
