/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 15:31:41 by hel-asli          #+#    #+#             */
/*   Updated: 2025/03/02 00:07:42 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	rotate(t_cub *cub, double rot_speed)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = cub->player.dir.x;
	cub->player.dir.x = cub->player.dir.x * cos(rot_speed)
		- cub->player.dir.y * sin(rot_speed);
	cub->player.dir.y = old_dir_x * sin(rot_speed)
		+ cub->player.dir.y * cos(rot_speed);
	old_plane_x = cub->player.plan.x;
	cub->player.plan.x = cub->player.plan.x * cos(rot_speed)
		- cub->player.plan.y * sin(rot_speed);
	cub->player.plan.y = old_plane_x * sin(rot_speed)
		+ cub->player.plan.y * cos(rot_speed);
}

int	is_valid_move(t_cub *cub, int x, int y)
{
	t_doors	*tmp;

	tmp = cub->doors;
	if (cub->map.map[y][x] == '0')
		return (1);
	if (cub->map.map[y][x] == 'P' || cub->map.map[y][x] == 'H')
	{
		while (tmp)
		{
			if (tmp->pos.x == x && tmp->pos.y == y && tmp->state != CLOSE
				&& tmp->state != CLOSING)
				return (1);
			tmp = tmp->next;
		}
	}
	return (0);
}

void	move_player_up_down(t_cub *cub, int dir)
{
	if (dir == -1)
	{
		if (is_valid_move(cub, (int)(cub->player.pos.x
				- (cub->player.dir.x * cub->player.move_speed))
			, (int)cub->player.pos.y))
			cub->player.pos.x -= cub->player.dir.x * cub->player.move_speed;
		if (is_valid_move(cub, (int)(cub->player.pos.x),
			(int)(cub->player.pos.y - cub->player.dir.y
			* cub->player.move_speed)))
			cub->player.pos.y -= cub->player.dir.y * cub->player.move_speed;
		return ;
	}
	if (is_valid_move(cub, (int)(cub->player.pos.x
			+ (cub->player.dir.x * cub->player.move_speed))
		, (int)cub->player.pos.y))
		cub->player.pos.x += cub->player.dir.x * cub->player.move_speed;
	if (is_valid_move(cub, (int)(cub->player.pos.x),
		(int)(cub->player.pos.y + cub->player.dir.y * cub->player.move_speed)))
		cub->player.pos.y += cub->player.dir.y * cub->player.move_speed;
}

void	move_left_and_right(t_cub *cub, int dir)
{
	if (dir == -1)
	{
		if (is_valid_move(cub, (int)(cub->player.pos.x - cub->player.plan.x
				* cub->player.move_speed), (int)(cub->player.pos.y)))
			cub->player.pos.x -= cub->player.plan.x * cub->player.move_speed;
		if (is_valid_move(cub, (int)(cub->player.pos.x), (int)(cub->player.pos.y
			- cub->player.plan.y * cub->player.move_speed)))
			cub->player.pos.y -= cub->player.plan.y * cub->player.move_speed;
		return ;
	}
	if (is_valid_move(cub, (int)(cub->player.pos.x + cub->player.plan.x
			* cub->player.move_speed), (int)(cub->player.pos.y)))
		cub->player.pos.x += cub->player.plan.x * cub->player.move_speed;
	if (is_valid_move(cub, (int)(cub->player.pos.x), (int)(cub->player.pos.y
		+ cub->player.plan.y * cub->player.move_speed)))
		cub->player.pos.y += cub->player.plan.y * cub->player.move_speed;
}
