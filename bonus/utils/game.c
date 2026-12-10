/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 19:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

static void	tick_feel(t_cub *cub)
{
	cub->recoil -= cub->dt * 70;
	if (cub->recoil < 0)
		cub->recoil = 0;
	if (cub->moving)
		cub->walk += cub->dt * 9;
	cub->sway += cub->dt * 4 * (2 * cub->moving - 1);
	if (cub->sway < 0)
		cub->sway = 0;
	if (cub->sway > 1)
		cub->sway = 1;
}

static void	tick_timers(t_cub *cub)
{
	cub->hurt -= cub->dt;
	cub->hitmark -= cub->dt;
	cub->flash -= cub->dt;
	cub->empty_cd -= cub->dt;
	cub->stage_time += cub->dt;
	cub->fade -= cub->dt * 1.5;
	if (cub->msg_timer > 0)
	{
		cub->msg_timer -= cub->dt;
		if (cub->msg_timer <= 0)
			set_text(cub, T_MSG, "");
	}
	tick_feel(cub);
}

static void	check_game_end(t_cub *cub)
{
	if (cub->hp <= 0)
		enter_end(cub, STATE_DEAD);
	else if (cub->total_enemies > 0 && cub->kills >= cub->total_enemies)
	{
		cub->end_timer += cub->dt;
		if (cub->end_timer > 1.2)
			enter_end(cub, STATE_WON);
	}
}

void	update_game(t_cub *cub)
{
	player_input(cub);
	update_door(cub);
	update_enemies(cub);
	update_pickups(cub);
	update_weapon_anim(cub);
	tick_timers(cub);
	check_game_end(cub);
}
