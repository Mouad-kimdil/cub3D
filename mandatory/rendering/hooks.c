/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/31 16:41:04 by mkimdil           #+#    #+#             */
/*   Updated: 2025/01/31 17:28:21 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "../../includes/cub3D.h"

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
int is_valid_move(t_cub *cub , int x, int y)
{
	if (cub->map.map[y][x] == '0')
		return (1);
	return (0);
}

void	move_player_up_down(t_cub *cub, int dir)
{
	if (dir == -1)
	{
		if (is_valid_move(cub, (int)(cub->player.pos.x - (cub->player.dir.x * cub->player.move_speed)) ,(int)cub->player.pos.y))
			cub->player.pos.x -= cub->player.dir.x * cub->player.move_speed;
		if (is_valid_move(cub , (int)(cub->player.pos.x),(int)(cub->player.pos.y - cub->player.dir.y * cub->player.move_speed)))
			cub->player.pos.y -= cub->player.dir.y * cub->player.move_speed;
		return ;
	}
	if (is_valid_move(cub, (int)(cub->player.pos.x + (cub->player.dir.x * cub->player.move_speed)) ,(int)cub->player.pos.y))
		cub->player.pos.x += cub->player.dir.x * cub->player.move_speed;
	if (is_valid_move(cub , (int)(cub->player.pos.x),(int)(cub->player.pos.y + cub->player.dir.y * cub->player.move_speed)))
		cub->player.pos.y += cub->player.dir.y * cub->player.move_speed;
}

void	move_left_and_right(t_cub *cub, int dir)
{
	if (dir == -1)
	{
		if (is_valid_move(cub, (int)(cub->player.pos.x - cub->player.plan.x * cub->player.move_speed), (int)(cub->player.pos.y)))
			cub->player.pos.x -= cub->player.plan.x * cub->player.move_speed;
		if (is_valid_move(cub, (int)(cub->player.pos.x), (int)(cub->player.pos.y - cub->player.plan.y * cub->player.move_speed)))
			cub->player.pos.y -= cub->player.plan.y * cub->player.move_speed;
		return ;
	}
	if (is_valid_move(cub, (int)(cub->player.pos.x + cub->player.plan.x * cub->player.move_speed), (int)(cub->player.pos.y)))
		cub->player.pos.x += cub->player.plan.x * cub->player.move_speed;
	if (is_valid_move(cub, (int)(cub->player.pos.x), (int)(cub->player.pos.y + cub->player.plan.y * cub->player.move_speed)))
			cub->player.pos.y += cub->player.plan.y * cub->player.move_speed;
}

void	hooks(void *param)
{
	t_cub	*cub;

	cub = (t_cub *)param;
	// ft_memset(cub->img->pixels, 0, WIDTH * HEIGHT * sizeof(uint32_t));
	if (mlx_is_key_down(cub->mlx, MLX_KEY_ESCAPE))
	{
		mlx_close_window(cub->mlx);
        mlx_delete_image(cub->mlx, cub->img);
		mlx_terminate(cub->mlx);
		clean_cub(cub);
		exit(EXIT_SUCCESS);
	}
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
    img_prepare(cub);
	raycast(cub);
	mlx_image_to_window(cub->mlx, cub->img, 0, 0);
}