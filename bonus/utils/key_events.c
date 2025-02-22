/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_events.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hamza <hamza@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 22:14:05 by hamza             #+#    #+#             */
/*   Updated: 2025/02/22 22:28:55 by hamza            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void door_keys(t_cub *cub)
{
	t_doors *last = target_door(cub->doors);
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

void move_keys(t_cub *cub)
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

void rotate_keys(t_cub *cub)
{
	if (mlx_is_key_down(cub->mlx, MLX_KEY_RIGHT))
		rotate(cub, cub->player.rot_speed);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_LEFT))
		rotate(cub, -cub->player.rot_speed);
}

void	weapon_keys(t_cub *cub)
{
		if (mlx_is_key_down(cub->mlx, MLX_KEY_1))
		{
			if (cub->sp != 1)
			{
				cub->val = 0;
				cub->move[0].tr = 1;
			}
			cub->sp = 1;
		}
		if (mlx_is_key_down(cub->mlx, MLX_KEY_2))
		{
			if (cub->sp != 2)
			{
				cub->val = 1;
				cub->move[1].tr = 1;
			}
			cub->sp = 2;
		}
		if (mlx_is_key_down(cub->mlx, MLX_KEY_Y))
		{
			cub->hands[cub->sp - 1].tr = 1;
		}
		if (mlx_is_mouse_down(cub->mlx, MLX_MOUSE_BUTTON_LEFT))
		{
			cub->shot[cub->sp - 1].check = 1;
			cub->num = get_num(cub->doors);
			cast_ray(cub);
			if (cub->tr == 1 && cub->animation == 1)
			{
				reduce_health(cub, cub->num);
				cub->tr = 0;
				cub->animation = 0;
			}
		}
		if (mlx_is_key_down(cub->mlx, MLX_KEY_R) || cub->reload.reload == 0)
		{
			if (cub->sp == 2 && cub->reload.reload < 12)
			{
				cub->reload.check = 1;
				cub->reload.reload = 12;
			}
		}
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