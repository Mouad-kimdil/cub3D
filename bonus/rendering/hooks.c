/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/12 21:09:35 by hel-asli          #+#    #+#             */
/*   Updated: 2025/01/12 21:09:37 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	rotate(t_cub *cub, double rot_speed)
{
	double	old_dir_x;
	double	old_plane_x;

    old_dir_x = cub->player.dir.x;	
	cub->player.dir.x = cub->player.dir.x * cos(rot_speed) - cub->player.dir.y * sin(rot_speed);
	cub->player.dir.y = old_dir_x * sin(rot_speed) + cub->player.dir.y * cos(rot_speed);
	old_plane_x = cub->player.plan.x;
	cub->player.plan.x = cub->player.plan.x * cos(rot_speed) - cub->player.plan.y * sin(rot_speed);
	cub->player.plan.y = old_plane_x * sin(rot_speed) + cub->player.plan.y * cos(rot_speed);
}


void	handle_mouse(t_cub *cub)
{
	static int	old_mouse_x;
	int			mouse_x;
	int			mouse_y;
	int			delta_x;

	mlx_get_mouse_pos(cub->mlx, &mouse_x, &mouse_y);
	delta_x = mouse_x - old_mouse_x;
	if (delta_x > 0)
		rotate(cub, cub->player.rot_speed + 0.1);
	else if (delta_x < 0)
		rotate(cub, -cub->player.rot_speed - 0.1);
	old_mouse_x = mouse_x;
}

void	move_player_up_down(t_cub *cub, int dir, t_doors *door)
{
	(void)door;
	if (dir == -1)
	{
		if (cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x - cub->player.dir.x * cub->player.move_speed)] == '0'
			|| (cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x - cub->player.dir.x * cub->player.move_speed)] == 'P' && door->state == OPEN))
			cub->player.pos.x -= cub->player.dir.x * cub->player.move_speed;
		if (cub->map.map[(int)(cub->player.pos.y - cub->player.dir.y * cub->player.move_speed)][(int)(cub->player.pos.x)] == '0'
			|| (cub->map.map[(int)(cub->player.pos.y - cub->player.dir.y * cub->player.move_speed)][(int)(cub->player.pos.x)] == 'P' && door->state == OPEN))
			cub->player.pos.y -= cub->player.dir.y * cub->player.move_speed;
		return ;
	}
	if (cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x + cub->player.dir.x * cub->player.move_speed)] == '0'
	 || (cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x + cub->player.dir.x * cub->player.move_speed)] == 'P' && door->state == OPEN))
		cub->player.pos.x += cub->player.dir.x * cub->player.move_speed;
	if (cub->map.map[(int)(cub->player.pos.y + cub->player.dir.y * cub->player.move_speed)][(int)(cub->player.pos.x)] == '0'
		|| (cub->map.map[(int)(cub->player.pos.y + cub->player.dir.y * cub->player.move_speed)][(int)(cub->player.pos.x)] == 'P' && door->state == OPEN))
		cub->player.pos.y += cub->player.dir.y * cub->player.move_speed;
}

void	move_left_and_right(t_cub *cub, int dir, t_doors *door)
{
	if (dir == -1)
	{
		if (cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x - cub->player.plan.x * cub->player.move_speed)] == '0'
		 || (cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x - cub->player.plan.x * cub->player.move_speed)] == 'P' && door->state == OPEN))
			cub->player.pos.x -= cub->player.plan.x * cub->player.move_speed;
		if (cub->map.map[(int)(cub->player.pos.y - cub->player.plan.y * cub->player.move_speed)][(int)(cub->player.pos.x)] == '0'
		 || (cub->map.map[(int)(cub->player.pos.y - cub->player.plan.y * cub->player.move_speed)][(int)(cub->player.pos.x)] == 'P' && door->state == OPEN))
			cub->player.pos.y -= cub->player.plan.y * cub->player.move_speed;
		return ;
	}
	if (cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x + cub->player.plan.x * cub->player.move_speed)] == '0'
	  || (cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x + cub->player.plan.x * cub->player.move_speed)] == 'P' && door->state == OPEN))
		cub->player.pos.x += cub->player.plan.x * cub->player.move_speed;
	if (cub->map.map[(int)(cub->player.pos.y + cub->player.plan.y * cub->player.move_speed)][(int)(cub->player.pos.x)] == '0'
	 || (cub->map.map[(int)(cub->player.pos.y + cub->player.plan.y * cub->player.move_speed)][(int)(cub->player.pos.x)] == 'P'  && door->state == OPEN))
		cub->player.pos.y += cub->player.plan.y * cub->player.move_speed;
}


void update_door(t_doors *door)
{
	if (!door)
		return ;
	float speed = 1.0;
	if (door->state == OPENING)
	{
		door->height -= 0.1 * speed;
		if (door->height <= 0.01)
		{
			door->height = 0.01;
			door->state = OPEN;
		}
	}
	else if (door->state == CLOSING)
	{
		door->height += 0.1 * speed;
		if (door->height >= 1.0)
		{
			door->height = 1.0;
			door->state = CLOSE;
		}
	}
}

void	hooks(void *param)
{
	t_cub	*cub;

	cub = (t_cub *)param;
	ft_memset(cub->img->pixels, 0, WIDTH * HEIGHT * sizeof(uint32_t));
	if (mlx_is_key_down(cub->mlx, MLX_KEY_ESCAPE))
	{
		mlx_close_window(cub->mlx);
        mlx_delete_image(cub->mlx, cub->img);
		mlx_terminate(cub->mlx);
		clean_cub(cub);
		exit(EXIT_SUCCESS);
	}
	t_doors *last = get_last_door(cub->doors);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_O) && last && last->state == CLOSE)
	{
		last->state = OPENING;
	}
	if (mlx_is_key_down(cub->mlx, MLX_KEY_C) && last && last->state == OPEN)
	{
		last->state = CLOSING;
	}
	update_door(last);
	// if (mlx_is_key_down(cub->mlx, MLX_KEY_O))
	// 	cub->door.door = cub->textures.op.png_texture;	
	// else if (mlx_is_key_down(cub->mlx, MLX_KEY_C))
	// 	cub->door.door = cub->textures.door.png_texture;
	if (mlx_is_key_down(cub->mlx, MLX_KEY_W))
		move_player_up_down(cub, 1, last);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_S))
		move_player_up_down(cub, -1, last);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_A))
		move_left_and_right(cub, -1, last);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_D))
		move_left_and_right(cub, 1, last);
    if (mlx_is_key_down(cub->mlx, MLX_KEY_RIGHT))
		rotate(cub, cub->player.rot_speed);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_LEFT))
		rotate(cub, -cub->player.rot_speed);
    handle_mouse(cub);
	raycast(cub);
	mlx_image_to_window(cub->mlx, cub->img, 0, 0);
}