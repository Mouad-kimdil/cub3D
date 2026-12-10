/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   combat.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 19:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

double	bullet_depth(t_cub *cub)
{
	cast_ray_calc(cub);
	cub->ray.hit = 0;
	while (!cub->ray.hit)
	{
		step_shot_ray(cub);
		if (bullet_blocked(cub, cub->ray.map_pos.x, cub->ray.map_pos.y))
			cub->ray.hit = 1;
	}
	if (cub->ray.side == HIT_VER)
		return ((cub->ray.map_pos.x - cub->player.pos.x
				+ (1 - cub->ray.step.x) / 2.0) / cub->ray.ray_dir.x);
	return ((cub->ray.map_pos.y - cub->player.pos.y
			+ (1 - cub->ray.step.y) / 2.0) / cub->ray.ray_dir.y);
}

static t_sprite	*find_target(t_cub *cub, double range)
{
	t_doors		*e;
	t_sprite	*best;
	double		best_depth;
	t_bill		b;

	best = NULL;
	best_depth = range;
	e = cub->doors;
	while (e)
	{
		if (e->type == SPRITE && e->sprite.state == ALIVE)
		{
			enemy_bill(&e->sprite, &b);
			if (bill_project(cub, &b) && b.depth < best_depth
				&& abs(b.screen_x - WIDTH / 2) < b.width / 3 + 4)
			{
				best = &e->sprite;
				best_depth = b.depth;
			}
		}
		e = e->next;
	}
	return (best);
}

void	damage_enemy(t_cub *cub, t_sprite *s, int dmg)
{
	s->health -= dmg;
	s->hit_timer = 0.15;
	s->alert = 1;
	cub->hitmark = 0.18;
	if (s->windup > 0)
	{
		s->windup = 0;
		s->attack_cd = 0.4;
	}
	sound_enemy(cub, s, SND_HIT, 1.0f);
	if (s->health > 0)
		return ;
	sound_enemy(cub, s, SND_ENEMY_DIE, 0.9f);
	s->state = DYING;
	s->death_timer = 0;
	cub->kills++;
}

void	shoot(t_cub *cub)
{
	double		range;
	t_sprite	*target;

	range = bullet_depth(cub);
	if (cub->sp == 1 && range > KNIFE_RANGE)
		range = KNIFE_RANGE;
	target = find_target(cub, range);
	cub->shots++;
	if (!target)
		return ;
	cub->hits++;
	if (cub->sp == 1)
		damage_enemy(cub, target, KNIFE_DAMAGE);
	else
		damage_enemy(cub, target, PISTOL_DAMAGE);
}

void	hurt_player(t_cub *cub, int dmg, t_vector from)
{
	cub->hp -= dmg;
	cub->hurt = HURT_TIME;
	cub->hurt_from = from;
	cub->hurt_dir = 1;
	sound_play(cub, SND_HURT, 1.0f);
	if (cub->hp < 0)
		cub->hp = 0;
}
