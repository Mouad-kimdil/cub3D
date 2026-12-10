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

int	key_pressed(t_cub *cub, keys_t key, int *prev)
{
	int	down;
	int	pressed;

	down = mlx_is_key_down(cub->mlx, key);
	pressed = (down && !*prev);
	*prev = down;
	return (pressed);
}

static void	door_sound(t_cub *cub, t_doors *d)
{
	t_vector	pos;

	pos.x = d->pos.x + 0.5;
	pos.y = d->pos.y + 0.5;
	if (d->type == HIDDEN)
		sound_at(cub, SND_DOOR, pos, 0.5f);
	else
		sound_at(cub, SND_DOOR, pos, 0.9f);
}

void	door_keys(t_cub *cub)
{
	t_doors	*d;

	d = target_door(cub->doors);
	if (!d || d->distance < 0 || d->distance >= 3)
		return ;
	if (mlx_is_key_down(cub->mlx, MLX_KEY_O) && d->state == CLOSE)
	{
		d->state = OPENING;
		door_sound(cub, d);
	}
	if (mlx_is_key_down(cub->mlx, MLX_KEY_C) && d->state == OPEN
		&& ((int)cub->player.pos.x != d->pos.x
			|| (int)cub->player.pos.y != d->pos.y))
	{
		d->state = CLOSING;
		door_sound(cub, d);
	}
}

void	move_keys(t_cub *cub)
{
	t_vector	mv;
	double		len;
	int			f;
	int			s;

	f = mlx_is_key_down(cub->mlx, MLX_KEY_W)
		- mlx_is_key_down(cub->mlx, MLX_KEY_S);
	s = mlx_is_key_down(cub->mlx, MLX_KEY_D)
		- mlx_is_key_down(cub->mlx, MLX_KEY_A);
	mv.x = cub->player.dir.x * f + cub->player.plan.x * s;
	mv.y = cub->player.dir.y * f + cub->player.plan.y * s;
	len = hypot(mv.x, mv.y);
	cub->moving = (len > 0.01);
	if (!cub->moving)
		return ;
	mv.x = mv.x / len * MOVE_SPEED * cub->dt;
	mv.y = mv.y / len * MOVE_SPEED * cub->dt;
	try_move(cub, &cub->player.pos, mv);
}

void	rotate_keys(t_cub *cub)
{
	if (mlx_is_key_down(cub->mlx, MLX_KEY_RIGHT))
		rotate(cub, ROT_SPEED * cub->dt);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_LEFT))
		rotate(cub, -ROT_SPEED * cub->dt);
}

void	cursor_mode(t_cub *cub)
{
	if (!key_pressed(cub, MLX_KEY_TAB, &cub->tab_prev))
		return ;
	cub->check = !cub->check;
	if (cub->check)
		mlx_set_cursor_mode(cub->mlx, MLX_MOUSE_DISABLED);
	else
		mlx_set_cursor_mode(cub->mlx, MLX_MOUSE_NORMAL);
	cub->mouse_init = 0;
}
