/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_events.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/24 01:02:55 by hel-asli          #+#    #+#             */
/*   Updated: 2025/03/02 00:44:55 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	door_keys(t_cub *cub)
{
	t_doors	*last;

	last = target_door(cub->doors);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_O) && last && last->state == CLOSE)
	{
		if (last->distance >= 0 && last->distance < 3)
			last->state = OPENING;
	}
	if (mlx_is_key_down(cub->mlx, MLX_KEY_C) && last && last->state == OPEN)
	{
		if (last->distance >= 0 && last->distance < 3)
			last->state = CLOSING;
	}
	update_door(cub);
}

void	move_keys(t_cub *cub)
{
	if (mlx_is_key_down(cub->mlx, MLX_KEY_W))
		move_player_up_down(cub, 1);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_S))
		move_player_up_down(cub, -1);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_A))
		move_left_and_right(cub, -1);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_D))
		move_left_and_right(cub, 1);
}

void	rotate_keys(t_cub *cub)
{
	if (mlx_is_key_down(cub->mlx, MLX_KEY_RIGHT))
		rotate(cub, cub->player.rot_speed);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_LEFT))
		rotate(cub, -cub->player.rot_speed);
}

void	cursor_mode(t_cub *cub)
{
	if (mlx_is_key_down(cub->mlx, MLX_KEY_TAB))
	{
		if (cub->check == 0)
		{
			mlx_set_cursor_mode(cub->mlx, MLX_MOUSE_DISABLED);
			cub->player.rot_speed = 0.05;
			cub->check = 1;
		}
		else if (cub->check == 1)
		{
			mlx_set_cursor_mode(cub->mlx, MLX_MOUSE_NORMAL);
			cub->player.rot_speed = 0.1;
			cub->check = 0;
		}
	}
}
