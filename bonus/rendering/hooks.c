/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/12 21:09:35 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/22 15:32:49 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"
#include "math.h"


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




void	loading_screen(t_cub *cub)
{
	for (int x = 0; x < WIDTH; x++)
	{
		cub->game.elem.tex_x = (int)((float)x * cub->game.tex->width / WIDTH);
		for (int y = 0; y < HEIGHT; y++)
		{
			cub->game.elem.tex_y = (int)((float)y * cub->game.tex->height / HEIGHT);
			if (cub->game.elem.tex_y >= 0 && (uint32_t)cub->game.elem.tex_y < cub->game.tex->height
					&& cub->game.elem.tex_x >= 0 && (uint32_t)cub->game.elem.tex_x < cub->game.tex->width)
			{
				cub->game.elem.colors.pixel = &cub->game.tex->pixels[(cub->game.elem.tex_y * cub->game.tex->width + cub->game.elem.tex_x) * 4];
				cub->game.elem.colors.red = cub->game.elem.colors.pixel[0];
				cub->game.elem.colors.green = cub->game.elem.colors.pixel[1];
				cub->game.elem.colors.blue = cub->game.elem.colors.pixel[2];
				cub->game.elem.colors.alpha = cub->game.elem.colors.pixel[3];
				cub->game.elem.color = ((cub->game.elem.colors.red << 24) | (cub->game.elem.colors.green << 16)
						| (cub->game.elem.colors.blue << 8) | (cub->game.elem.colors.alpha));
				if (cub->game.elem.colors.alpha > 0)
					mlx_put_pixel(cub->img, x, y, cub->game.elem.color);
			}
		}
	}
}

void	hooks(void *param)
{
	t_cub	*cub;

	cub = (t_cub *)param;
	raycast(cub);
	draw_minimap(cub);
	pthread_mutex_lock(&cub->game.load_mutex);
	if (cub->game.loading_complete == STATE_LOADING)
		loading_screen(cub);
	else
	{
		draw_crosshair(cub);
		if (cub->reload.check == 1)
			reload_weapon(cub);
		else if (cub->shot[cub->sp - 1].check == 1)
			render_shot(cub);
		else if (cub->move[cub->val].tr == 1)
			render_move(cub);
		else if (cub->hands[cub->sp - 1].tr == 0)
			render_hands(cub);
		else if (cub->hands[cub->sp - 1].tr == 1)
			render_weapon(cub);
	}
	pthread_mutex_unlock(&cub->game.load_mutex);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_ESCAPE))
		cleanup(cub);
	t_doors *last = get_last_door(cub->doors);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_O) && last && last->state == CLOSE)
	{
		if (last->distance >= 0 && last->distance < 2)
			last->state = OPENING;
	}
	if (mlx_is_key_down(cub->mlx, MLX_KEY_C) && last && last->state == OPEN)
	{
		if (last->distance >= 0 && last->distance < 2)
			last->state = CLOSING;
	}
	update_door(last, cub);
	pthread_mutex_lock(&cub->game.load_mutex);
	if (cub->game.loading_complete == STATE_RUNNING)
	{

		if (mlx_is_key_down(cub->mlx, MLX_KEY_W))
			move_player_up_down(cub, 1);
		if (mlx_is_key_down(cub->mlx, MLX_KEY_S))
			move_player_up_down(cub, -1);
		if (mlx_is_key_down(cub->mlx, MLX_KEY_A))
			move_left_and_right(cub, -1);
		if (mlx_is_key_down(cub->mlx, MLX_KEY_D))
			move_left_and_right(cub, 1);
		if (mlx_is_key_down(cub->mlx, MLX_KEY_RIGHT))
			rotate(cub, cub->player.rot_speed);
		if (mlx_is_key_down(cub->mlx, MLX_KEY_LEFT))
			rotate(cub, -cub->player.rot_speed);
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
		handle_mouse(cub);
	}
	pthread_mutex_unlock(&cub->game.load_mutex);
	rays_clear(cub->doors);
}
