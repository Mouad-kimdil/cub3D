/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_animation.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:02:33 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:21:15 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	update_weapon(t_cub *cub, int *x)
{
	static double	last_time = 0;
	double			current_time;
	double			delta_time;

	current_time = mlx_get_time();
	delta_time = current_time - last_time;
	last_time = current_time;
	cub->weapon[cub->sp - 1].frame_timer += delta_time;
	if (cub->weapon[cub->sp - 1].frame_timer >= FRAME_DURATION)
	{
		cub->weapon[cub->sp - 1].frame_timer = 0;
		cub->weapon[cub->sp - 1].current_frame = (cub->weapon[
				cub->sp - 1].current_frame + 1)
			% cub->weapon[cub->sp - 1].num_of_frames;
		cub->weapon[cub->sp - 1].tex = cub->weapon[cub->sp - 1].frames[
			cub->weapon[cub->sp - 1].current_frame];
		if ((cub->weapon[cub->sp - 1].num_of_frames - 1) == cub->weapon[
				cub->sp - 1].current_frame)
			cub->hands[cub->sp - 1].tr = 0;
	}
	(*x) = -1;
}

void	update_shot(t_cub *cub, int *x)
{
	cub->shot[cub->sp - 1].current_frame = (cub->shot[
			cub->sp - 1].current_frame + 1)
		% cub->shot[cub->sp - 1].num_of_frames;
	cub->shot[cub->sp - 1].tex = cub->shot[cub->sp - 1].frames[
		cub->shot[cub->sp - 1].current_frame];
	if ((cub->shot[cub->sp - 1].num_of_frames - 1) == cub->shot[
			cub->sp - 1].current_frame)
	{
		if (cub->sp == 2)
			cub->reload.reload--;
		cub->shot[cub->sp - 1].check = 0;
		cub->animation = 1;
	}
	(*x) = -1;
}

void	update_reload(t_cub *cub, int *x)
{
	cub->reload.current_frame = (cub->reload.current_frame + 1)
		% cub->reload.num_of_frames;
	cub->reload.tex = cub->reload.frames[cub->reload.current_frame];
	if ((cub->reload.num_of_frames - 1) == cub->reload.current_frame)
		cub->reload.check = 0;
	(*x) = -1;
}

void	update_move(t_cub *cub, int *x)
{
	cub->move[cub->val].current_frame = (cub->move[cub->val].current_frame + 1)
		% cub->move[cub->val].num_of_frames;
	cub->move[cub->val].tex = cub->move[cub->val].frames[
		cub->move[cub->val].current_frame];
	if ((cub->move[cub->val].num_of_frames - 1) == cub->move[
			cub->val].current_frame)
		cub->move[cub->val].tr = 0;
	*x = -1;
}
