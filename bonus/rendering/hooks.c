/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/12 21:09:35 by hel-asli          #+#    #+#             */
/*   Updated: 2025/01/25 16:38:55 by hel-asli         ###   ########.fr       */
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

void	move_player_up_down(t_cub *cub, int dir)
{
	if (dir == -1)
	{
		if (cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x - cub->player.dir.x * cub->player.move_speed)] == '0'
			|| (cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x - cub->player.dir.x * cub->player.move_speed)] == 'P' ||
				cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x - cub->player.dir.x * cub->player.move_speed)] == 'H'))
			cub->player.pos.x -= cub->player.dir.x * cub->player.move_speed;
		if (cub->map.map[(int)(cub->player.pos.y - cub->player.dir.y * cub->player.move_speed)][(int)(cub->player.pos.x)] == '0'
			|| (cub->map.map[(int)(cub->player.pos.y - cub->player.dir.y * cub->player.move_speed)][(int)(cub->player.pos.x)] == 'P' || cub->map.map[(int)(cub->player.pos.y - cub->player.dir.y * cub->player.move_speed)][(int)(cub->player.pos.x)] == 'H'))
			cub->player.pos.y -= cub->player.dir.y * cub->player.move_speed;
		return ;
	}
	if (cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x + cub->player.dir.x * cub->player.move_speed)] == '0'
	 || (cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x + cub->player.dir.x * cub->player.move_speed)] == 'P' ||
	 cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x + cub->player.dir.x * cub->player.move_speed)] == 'H'))
		cub->player.pos.x += cub->player.dir.x * cub->player.move_speed;
	if (cub->map.map[(int)(cub->player.pos.y + cub->player.dir.y * cub->player.move_speed)][(int)(cub->player.pos.x)] == '0'
		|| (cub->map.map[(int)(cub->player.pos.y + cub->player.dir.y * cub->player.move_speed)][(int)(cub->player.pos.x)] == 'P'
		 || cub->map.map[(int)(cub->player.pos.y + cub->player.dir.y * cub->player.move_speed)][(int)(cub->player.pos.x)] == 'H'))
		cub->player.pos.y += cub->player.dir.y * cub->player.move_speed;
}

void	move_left_and_right(t_cub *cub, int dir)
{
	if (dir == -1)
	{
		if (cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x - cub->player.plan.x * cub->player.move_speed)] == '0'
		 || (cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x - cub->player.plan.x * cub->player.move_speed)] == 'P'
		  || cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x - cub->player.plan.x * cub->player.move_speed)] == 'H'))
			cub->player.pos.x -= cub->player.plan.x * cub->player.move_speed;
		if (cub->map.map[(int)(cub->player.pos.y - cub->player.plan.y * cub->player.move_speed)][(int)(cub->player.pos.x)] == '0' ||
			(cub->map.map[(int)(cub->player.pos.y - cub->player.plan.y * cub->player.move_speed)][(int)(cub->player.pos.x)] == 'P'
			 || cub->map.map[(int)(cub->player.pos.y - cub->player.plan.y * cub->player.move_speed)][(int)(cub->player.pos.x)] == 'H'))
			cub->player.pos.y -= cub->player.plan.y * cub->player.move_speed;
		return ;
	}
	if (cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x + cub->player.plan.x * cub->player.move_speed)] == '0'
	  || (cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x + cub->player.plan.x * cub->player.move_speed)] == 'P'
	   || cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x + cub->player.plan.x * cub->player.move_speed)] == 'H'))
		cub->player.pos.x += cub->player.plan.x * cub->player.move_speed;
	if (cub->map.map[(int)(cub->player.pos.y + cub->player.plan.y * cub->player.move_speed)][(int)(cub->player.pos.x)] == '0'
	 || (cub->map.map[(int)(cub->player.pos.y + cub->player.plan.y * cub->player.move_speed)][(int)(cub->player.pos.x)] == 'P'
	  || cub->map.map[(int)(cub->player.pos.y + cub->player.plan.y * cub->player.move_speed)][(int)(cub->player.pos.x)] == 'H'))
		cub->player.pos.y += cub->player.plan.y * cub->player.move_speed;
}


void update_door(t_doors *door, t_cub *cub)
{
	if (!door)
		return ;
	float speed = 1.0;
	if (door->type == SLIDE_UP)
	{
		if (door->state == OPENING)
		{
			door->height -= 0.02 * speed;
			if (door->height <= 0.01)
			{
				door->height = 0.01;
				door->state = OPEN;
			}
		}
		else if (door->state == CLOSING)
		{
			door->height += 0.02 * speed;
			if (door->height >= 1.0)
			{
				door->height = 1.0;
				door->state = CLOSE;
			}
		}
	}
	else
	{
		if (door->state == OPENING)
		{
			door->door = cub->open_hidden_png;
			door->state = OPEN;
		}
		else if (door->state == CLOSING)
		{
			door->door = cub->close_hidden_png;
			door->state = CLOSE;
		}
	}
}

void	hooks(void *param)
{
	t_cub	*cub;
	cub = (t_cub *)param;
	raycast(cub);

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
		if (last->distance < 2)
			last->state = OPENING;
	}
	if (mlx_is_key_down(cub->mlx, MLX_KEY_C) && last && last->state == OPEN)
	{
		last->state = CLOSING;
	}
	update_door(last, cub);
	// if (mlx_is_key_down(cub->mlx, MLX_KEY_O))
	// 	cub->door.door = cub->textures.op.png_texture;	
	// else if (mlx_is_key_down(cub->mlx, MLX_KEY_C))
	// 	cub->door.door = cub->textures.door.png_texture;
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
    handle_mouse(cub);
	t_doors *current = cub->doors;
	while (current)
	{
		rays_clear(current->ray);
		current->ray = NULL;
		current->distance = -1;
		current->f = 0;
		current = current->next;
	}
}