/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_ai.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 19:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

static int	line_of_sight(t_cub *cub, t_vector from, double dist)
{
	t_vector	step;
	int			n;
	int			i;

	n = (int)(dist / 0.25) + 1;
	step.x = (cub->player.pos.x - from.x) / n;
	step.y = (cub->player.pos.y - from.y) / n;
	i = 1;
	while (i < n)
	{
		from.x += step.x;
		from.y += step.y;
		if (!cell_walkable(cub, (int)from.x, (int)from.y))
			return (0);
		i++;
	}
	return (1);
}

static int	crowded(t_cub *cub, t_sprite *s, t_vector next)
{
	t_doors	*o;
	double	my_dist;

	my_dist = dist_to(cub, s->pos);
	o = cub->doors;
	while (o)
	{
		if (o->type == SPRITE && &o->sprite != s && o->sprite.state != DEAD
			&& hypot(o->sprite.pos.x - next.x, o->sprite.pos.y - next.y) < 0.6
			&& dist_to(cub, o->sprite.pos) < my_dist)
			return (1);
		o = o->next;
	}
	return (0);
}

static void	enemy_chase(t_cub *cub, t_sprite *s, t_vector d, double dist)
{
	t_vector	mv;
	t_vector	next;

	if (!s->alert)
	{
		s->alert = 1;
		s->attack_cd = 0.6;
	}
	mv.x = d.x / dist * ENEMY_SPEED * cub->dt;
	mv.y = d.y / dist * ENEMY_SPEED * cub->dt;
	next.x = s->pos.x + mv.x;
	next.y = s->pos.y + mv.y;
	if (dist > ENEMY_REACH * 0.85 && !crowded(cub, s, next))
	{
		try_move(cub, &s->pos, mv);
		s->moving = 1;
	}
	if (dist < ENEMY_REACH && s->attack_cd <= 0)
	{
		hurt_player(cub, ENEMY_DAMAGE);
		s->attack_cd = ENEMY_COOLDOWN;
	}
}

static void	update_enemy(t_cub *cub, t_sprite *s)
{
	t_vector	d;
	double		dist;

	s->hit_timer -= cub->dt;
	s->attack_cd -= cub->dt;
	if (s->state == DYING)
	{
		s->death_timer += cub->dt;
		if (s->death_timer >= DEATH_TIME)
		{
			s->state = DEAD;
			spawn_pickup(cub, s);
		}
		return ;
	}
	d.x = cub->player.pos.x - s->pos.x;
	d.y = cub->player.pos.y - s->pos.y;
	dist = hypot(d.x, d.y);
	s->moving = 0;
	if ((dist < ENEMY_SIGHT || s->alert) && line_of_sight(cub, s->pos, dist))
		enemy_chase(cub, s, d, dist);
	s->bob += cub->dt * (2 + 7 * s->moving);
}

void	update_enemies(t_cub *cub)
{
	t_doors	*e;

	e = cub->doors;
	while (e)
	{
		if (e->type == SPRITE && e->sprite.state != DEAD)
			update_enemy(cub, &e->sprite);
		e = e->next;
	}
}
