/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_weapon.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 23:36:41 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/23 23:52:58 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

static void	try_reload(t_cub *cub)
{
	int	take;

	if (cub->sp != 2 || cub->reload.check || cub->shot[1].check
		|| cub->reload.reload >= MAG_SIZE || cub->ammo <= 0)
		return ;
	if (!mlx_is_key_down(cub->mlx, MLX_KEY_R) && cub->reload.reload > 0)
		return ;
	take = MAG_SIZE - cub->reload.reload;
	if (take > cub->ammo)
		take = cub->ammo;
	cub->reload.reload += take;
	cub->ammo -= take;
	cub->reload.check = 1;
}

static void	try_shoot(t_cub *cub)
{
	t_shot	*shot;

	if (!mlx_is_mouse_down(cub->mlx, MLX_MOUSE_BUTTON_LEFT))
		return ;
	shot = &cub->shot[cub->sp - 1];
	if (shot->check || cub->reload.check || cub->move[cub->val].tr)
		return ;
	if (cub->sp == 2 && cub->reload.reload <= 0)
	{
		show_msg(cub, "NO AMMO");
		return ;
	}
	shot->check = 1;
	shot->impact = 0;
	if (cub->sp == 2)
	{
		cub->reload.reload--;
		cub->recoil = 14;
	}
}

static void	switch_weapon(t_cub *cub, int sp)
{
	t_shot	*shot;

	if (cub->sp == sp || cub->reload.check == 1)
		return ;
	shot = &cub->shot[cub->sp - 1];
	shot->check = 0;
	shot->current_frame = shot->num_of_frames - 1;
	cub->val = sp - 1;
	cub->move[sp - 1].tr = 1;
	cub->sp = sp;
}

void	weapon_keys(t_cub *cub)
{
	if (mlx_is_key_down(cub->mlx, MLX_KEY_1))
		switch_weapon(cub, 1);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_2))
		switch_weapon(cub, 2);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_Y))
		cub->hands[cub->sp - 1].tr = 1;
	try_reload(cub);
	try_shoot(cub);
}
