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

static double	sgn(double v)
{
	if (v > 0)
		return (1);
	if (v < 0)
		return (-1);
	return (0);
}

void	try_move(t_cub *cub, t_vector *pos, t_vector mv)
{
	if (cell_walkable(cub, (int)(pos->x + mv.x + sgn(mv.x) * WALL_MARGIN),
		(int)pos->y))
		pos->x += mv.x;
	if (cell_walkable(cub, (int)pos->x,
		(int)(pos->y + mv.y + sgn(mv.y) * WALL_MARGIN)))
		pos->y += mv.y;
}

void	player_input(t_cub *cub)
{
	door_keys(cub);
	move_keys(cub);
	rotate_keys(cub);
	cursor_mode(cub);
	weapon_keys(cub);
	handle_mouse(cub);
}
