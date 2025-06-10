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

bool	check_mouse(int check, int mouse_x, int mouse_y)
{
	return ((mouse_x < 0 || mouse_x > WIDTH
			|| mouse_y < 0 || mouse_y > HEIGHT) && check == 0);
}

void	handle_mouse(t_cub *cub)
{
	static int	old_mouse_x;
	int			mouse_x;
	int			mouse_y;
	int			delta_x;

	mlx_get_mouse_pos(cub->mlx, &mouse_x, &mouse_y);
	if (!check_mouse(cub->check, mouse_x, mouse_y))
	{
		delta_x = mouse_x - old_mouse_x;
		if (delta_x > 0)
			rotate(cub, cub->player.rot_speed + 0.1);
		else if (delta_x < 0)
			rotate(cub, -cub->player.rot_speed - 0.1);
		old_mouse_x = mouse_x;
	}
}

// Input -> Side-Effect == Transformation -> Output

void	hooks(void *param)
{
	t_cub	*cub;

	cub = (t_cub *)param;
	raycast(cub);
	draw_minimap(cub);
	load_page(cub);
	door_keys(cub);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_ESCAPE))
		cleanup(cub);
	pthread_mutex_lock(&cub->game.load_mutex);
	if (cub->game.loading_complete == STATE_RUNNING)
	{
		move_keys(cub);
		rotate_keys(cub);
		cursor_mode(cub);
		weapon_keys(cub);
		handle_mouse(cub);
	}
	pthread_mutex_unlock(&cub->game.load_mutex);
	rays_clear(cub->doors);
}
