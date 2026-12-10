/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/12 21:09:35 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/22 23:21:52 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	handle_mouse(t_cub *cub)
{
	int	mouse_x;
	int	mouse_y;

	mlx_get_mouse_pos(cub->mlx, &mouse_x, &mouse_y);
	if (!cub->mouse_init)
	{
		cub->mouse_x = mouse_x;
		cub->mouse_init = 1;
	}
	if (cub->check == 1 || (mouse_x >= 0 && mouse_x <= WIDTH
			&& mouse_y >= 0 && mouse_y <= HEIGHT))
		rotate(cub, (mouse_x - cub->mouse_x) * MOUSE_SENS);
	cub->mouse_x = mouse_x;
}

void	render_frame(t_cub *cub)
{
	rays_clear(cub->doors);
	raycast(cub);
	render_weapon(cub);
	draw_crosshair(cub);
	apply_effects(cub);
	draw_hud(cub);
	draw_minimap(cub);
}

void	hooks(void *param)
{
	t_cub	*cub;

	cub = (t_cub *)param;
	cub->dt = cub->mlx->delta_time;
	if (cub->dt > 0.05)
		cub->dt = 0.05;
	cub->time += cub->dt;
	if (mlx_is_key_down(cub->mlx, MLX_KEY_ESCAPE))
		cleanup(cub);
	sound_keys(cub);
	if (cub->state == STATE_LOADING || cub->state == STATE_READY)
	{
		intro_frame(cub);
		return ;
	}
	if (cub->state == STATE_RUNNING)
	{
		if (key_pressed(cub, MLX_KEY_P, &cub->p_prev))
			pause_game(cub);
		else
			update_game(cub);
	}
	else if (cub->state == STATE_PAUSED)
	{
		if (key_pressed(cub, MLX_KEY_P, &cub->p_prev))
			resume_game(cub);
	}
	else
		end_screen_keys(cub);
	render_frame(cub);
}
