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
		sound_enemy(cub, s, SND_ALERT, 0.8f);
	}
	mv.x = d.x / dist * s->speed * cub->dt;
	mv.y = d.y / dist * s->speed * cub->dt;
	next.x = s->pos.x + mv.x;
	next.y = s->pos.y + mv.y;
	if (dist > ENEMY_REACH * 0.85 && !crowded(cub, s, next))
	{
		try_move(cub, &s->pos, mv);
		s->moving = 1;
	}
	if (dist < ENEMY_REACH && s->attack_cd <= 0)
	{
		s->windup = ENEMY_WINDUP;
		sound_enemy(cub, s, SND_WINDUP, 0.7f);
	}
}

/* The enemy stands still and glows during the wind-up, then hits only if
 * the player is still close: stepping back in time dodges the attack. */
static void	enemy_strike(t_cub *cub, t_sprite *s, double dist)
{
	s->windup -= cub->dt;
	if (s->windup > 0)
		return ;
	s->windup = 0;
	if (dist < ENEMY_REACH * 1.25)
		hurt_player(cub, s->damage, s->pos);
	s->attack_cd = s->cooldown;
}

static void	update_enemy(t_cub *cub, t_sprite *s)
{
	t_vector	d;
	double		dist;
	int			los;

	s->hit_timer -= cub->dt;
	s->attack_cd -= cub->dt;
	if (s->state == DYING)
	{
		s->visible = 0;
		s->windup = 0;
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
	los = 0;
	if (dist < MINIMAP_SIGHT || s->alert)
		los = line_of_sight(cub, s->pos, dist);
	s->visible = los && dist < MINIMAP_SIGHT;
	if (s->windup > 0)
		enemy_strike(cub, s, dist);
	else if (los && (dist < ENEMY_SIGHT || s->alert))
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

static void	set_kind(t_sprite *s, int kind)
{
	s->kind = kind;
	s->max_hp = ENEMY_HP;
	s->speed = ENEMY_SPEED;
	s->damage = ENEMY_DAMAGE;
	s->cooldown = ENEMY_COOLDOWN;
	s->scale = 0.9;
	if (kind == KIND_FAST)
	{
		s->max_hp = 3;
		s->speed = 2.3;
		s->damage = 5;
		s->cooldown = 0.8;
		s->scale = 0.8;
	}
	else if (kind == KIND_TANK)
	{
		s->max_hp = 10;
		s->speed = 0.9;
		s->damage = 15;
		s->cooldown = 1.7;
		s->scale = 1.1;
	}
	s->health = s->max_hp;
}

/* Kinds are picked from the enemy's index so a map always plays the same way;
 * later stages get more tanks. */
void	setup_enemy_kind(t_cub *cub, t_sprite *s)
{
	int	h;
	int	stage;

	stage = cub->stage;
	if (stage < 0)
		stage = 0;
	h = (s->num * 37 + 11) % 10;
	if (h < 1 + (stage >= 2) + (stage >= 4))
		set_kind(s, KIND_TANK);
	else if (h >= 7)
		set_kind(s, KIND_FAST);
	else
		set_kind(s, KIND_NORMAL);
}
