/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_events.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 22:14:05 by hamza             #+#    #+#             */
/*   Updated: 2025/02/23 23:38:34 by hel-asli         ###   ########.fr       */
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
			cub->check = 1;
		}
		else if (cub->check == 1)
		{
			mlx_set_cursor_mode(cub->mlx, MLX_MOUSE_NORMAL);
			cub->check = 0;
		}
	}
}
