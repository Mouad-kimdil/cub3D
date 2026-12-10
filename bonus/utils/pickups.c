/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pickups.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 19:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	spawn_pickup(t_cub *cub, t_sprite *s)
{
	t_pickup	*p;

	p = &cub->pickups[s->num];
	p->pos = s->pos;
	p->active = 1;
	p->bob = 0;
	p->type = PICK_AMMO;
	if (cub->hp < 60 || rand() % 2)
		p->type = PICK_HEALTH;
}

static int	apply_pickup(t_cub *cub, t_pickup *p)
{
	char	buf[TEXT_LEN];

	buf[0] = '\0';
	if (p->type == PICK_HEALTH)
	{
		if (cub->hp >= MAX_HP)
			return (0);
		cub->hp += HEAL_AMOUNT;
		if (cub->hp > MAX_HP)
			cub->hp = MAX_HP;
		str_add(buf, "+");
		num_add(buf, HEAL_AMOUNT);
		str_add(buf, " HP");
		sound_play(cub, SND_PICK_HEALTH, 0.9f);
	}
	else
	{
		cub->ammo += AMMO_PICKUP;
		str_add(buf, "+");
		num_add(buf, AMMO_PICKUP);
		str_add(buf, " AMMO");
		sound_play(cub, SND_PICK_AMMO, 0.9f);
	}
	show_msg(cub, buf);
	return (1);
}

void	update_pickups(t_cub *cub)
{
	t_pickup	*p;
	int			i;

	i = 0;
	while (i < cub->total_enemies)
	{
		p = &cub->pickups[i];
		if (p->active)
		{
			p->bob += cub->dt * 3;
			if (dist_to(cub, p->pos) < 0.6 && apply_pickup(cub, p))
				p->active = 0;
		}
		i++;
	}
}
