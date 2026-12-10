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

void	stats_text(t_cub *cub)
{
	char	buf[TEXT_LEN];
	int		t;

	t = (int)cub->stage_time;
	buf[0] = '\0';
	str_add(buf, "TIME ");
	num_add(buf, t / 60);
	str_add(buf, t % 60 < 10 ? ":0" : ":");
	num_add(buf, t % 60);
	str_add(buf, "   KILLS ");
	num_add(buf, cub->kills);
	str_add(buf, "/");
	num_add(buf, cub->total_enemies);
	set_text(cub, T_STATS1, buf);
	buf[0] = '\0';
	str_add(buf, "SECRETS ");
	num_add(buf, cub->secrets);
	str_add(buf, "/");
	num_add(buf, cub->secrets_total);
	str_add(buf, "   ACCURACY ");
	if (cub->shots > 0)
	{
		num_add(buf, cub->hits * 100 / cub->shots);
		str_add(buf, "%");
	}
	else
		str_add(buf, "-");
	set_text(cub, T_STATS2, buf);
}

static void	win_text(t_cub *cub)
{
	stats_text(cub);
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
		sound_play(cub, SND_CLEAR, 0.9f);
		win_text(cub);
		return ;
	}
	sound_play(cub, SND_DEATH, 0.9f);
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

void	pause_game(t_cub *cub)
{
	cub->state = STATE_PAUSED;
	cub->texts[T_TITLE].color = 0xFFFFFFFF;
	set_text(cub, T_TITLE, "PAUSED");
	set_text(cub, T_SUB, "PRESS P TO RESUME");
}

void	resume_game(t_cub *cub)
{
	cub->state = STATE_RUNNING;
	set_text(cub, T_TITLE, "");
	set_text(cub, T_SUB, "");
	cub->mouse_init = 0;
}
