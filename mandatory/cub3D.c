/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 23:15:36 by hel-asli          #+#    #+#             */
/*   Updated: 2025/01/31 17:29:21 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3D.h"

double	*set_val(double x1, double x2, double x3, double x4)
{
	double	*arr;

	arr = malloc(sizeof(double) * 4);
	arr[0] = x1;
	arr[1] = x2;
	arr[2] = x3;
	arr[3] = x4;
	return (arr);
}

void	set_direction(t_cub *cub)
{
	cub->direction.dir = ft_strdup("NSEW");
	cub->direction.dir_x = set_val(0, 0, 1, -1);
	cub->direction.dir_y = set_val(-1, 1, 0, 0);
	cub->direction.plane_x = set_val(0.70, -0.70, 0, 0);
	cub->direction.plane_y = set_val(0, 0, 0.70, -0.70);
}

void	set_player_dir(t_cub *cub, char dir, int x, int y)
{
	int	i;

	cub->player.pos.x = x + 0.5;
	cub->player.pos.y = y + 0.5;
	cub->map.map[y][x] = '0';
	i = 0;
	while (i < 4)
	{
		if (dir == cub->direction.dir[i])
		{
			cub->player.dir.x = cub->direction.dir_x[i];
			cub->player.dir.y = cub->direction.dir_y[i];
			cub->player.plan.x = cub->direction.plane_x[i];
			cub->player.plan.y = cub->direction.plane_y[i];
			break ;
		}
		i++;
	}
}

void    find_player(t_cub *cub)
{
	int		x;
	int		y;
	char	dir;
	int		f;

	y = 0;
	f = 0;
    cub->player.move_speed = 0.1;
    cub->player.rot_speed = 0.1;
	while (cub->map.map[y])
	{
		x = 0;
		while (cub->map.map[y][x])
		{
			dir	= cub->map.map[y][x];
			if (dir == 'N' || dir == 'S' || dir == 'E' || dir == 'W')
			{
				set_player_dir(cub, dir, x, y);
				f = 1;
				break ;
			}
			x++;
		}
		if (f)
			break ;
		y++;
	}
}



void draw_line(t_cub *cub, int y, uint32_t color)
{
    int i = 0;
    while (i < WIDTH)
    {
        mlx_put_pixel(cub->img, i, y, color);
        i++;
    }
}

void img_prepare(t_cub *cub)
{
    int y = 0;
    
    while (y < HEIGHT / 2)
    {
        draw_line(cub, y, cub->ceil_color);
        y++;   
    }
    while (y < HEIGHT)
    {
        draw_line(cub, y, cub->floor_color);
        y++;
    }
}

int main(int ac, char **av)
{
    t_cub   cub;

    basic_parse(&cub, ac, av);
    read_map(&cub);
    parse_map_content(&cub);
    load_text(&cub);
    set_direction(&cub);
    find_player(&cub);
    cub.mlx = mlx_init(WIDTH, HEIGHT, "cub3D", false);
    if (!cub.mlx)
        ft_error(&cub, 1);
    cub.img = mlx_new_image(cub.mlx, WIDTH, HEIGHT);
    if (!cub.img)
        ft_error(&cub, 1);
    mlx_loop_hook(cub.mlx, hooks, &cub);
    mlx_loop(cub.mlx);
    mlx_delete_image(cub.mlx, cub.img);
    clean_text(&cub);
    mlx_terminate(cub.mlx);
    clean_cub(&cub);
    return (0);
}
