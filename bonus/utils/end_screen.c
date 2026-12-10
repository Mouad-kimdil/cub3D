/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   end_screen.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 22:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 22:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

static void	win_text(t_cub *cub)
{
	cub->texts[T_TITLE].color = 0xFFD54FFF;
	if (cub->stage >= 0 && cub->stage < STAGE_COUNT - 1)
	{
		set_text(cub, T_TITLE, "STAGE CLEAR");
		set_text(cub, T_SUB, "PRESS ENTER FOR NEXT STAGE");
		return ;
	}
	set_text(cub, T_TITLE, "VICTORY");
	if (cub->stage == STAGE_COUNT - 1)
		set_text(cub, T_SUB, "ALL STAGES CLEAR - ENTER");
	else
		set_text(cub, T_SUB, "PRESS ENTER TO RESTART");
}

void	enter_end(t_cub *cub, t_game_state state)
{
	cub->state = state;
	cub->msg_timer = 0;
	set_text(cub, T_MSG, "");
	if (state == STATE_WON)
	{
		win_text(cub);
		return ;
	}
	cub->texts[T_TITLE].color = 0xE53935FF;
	set_text(cub, T_TITLE, "YOU DIED");
	set_text(cub, T_SUB, "PRESS ENTER TO RESTART");
}

void	end_screen_keys(t_cub *cub)
{
	if (!key_pressed(cub, MLX_KEY_ENTER, &cub->enter_prev))
		return ;
	if (cub->state == STATE_WON && cub->stage >= 0)
		go_to_stage(cub, (cub->stage + 1) % STAGE_COUNT);
	else
		reset_game(cub);
}
