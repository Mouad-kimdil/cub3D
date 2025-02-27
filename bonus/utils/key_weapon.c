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

void	weapon_keys_helper(t_cub *cub)
{
	if (mlx_is_key_down(cub->mlx, MLX_KEY_Y))
		cub->hands[cub->sp - 1].tr = 1;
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
	weapon_keys_helper(cub);
}
