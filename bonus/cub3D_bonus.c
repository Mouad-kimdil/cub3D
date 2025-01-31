/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 23:15:36 by hel-asli          #+#    #+#             */
/*   Updated: 2025/01/27 22:50:47 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3D_bonus.h"

void print_cub(t_cub *cub)
{
    printf("\e[0;31m");
    printf("--------------------------------------------\n");
    printf("no : [%s]\n", cub->textures.north.path);
    printf("so : [%s]\n", cub->textures.south.path);
    printf("ea : [%s]\n", cub->textures.west.path);
    printf("we : [%s]\n", cub->textures.east.path);
    printf("ceil : [%s]\n", cub->textures.ceil.path);
    printf("floor : [%s]\n", cub->textures.floor.path);
    if (cub->map.map)
    {
        for (int i = 0; cub->map.map[i]; i++)
            printf("[%s]\n", cub->map.map[i]);
    }
    else
        printf("map : (null)\n");
    printf("--------------------------------------------\n");
    printf("\e[0;37m");
}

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
    int     f;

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
                break;
            }
			x++;
		}
        if (f)
            break ;
		y++;
	}
}


mlx_texture_t *chose_texture(t_cub *cub)
{
	mlx_texture_t *t;

	t = NULL;
	if (!cub->raycast.side)
	{
		if (cub->raycast.ray_dir.x > 0)
			t = cub->textures.east.png_texture;
		else
			t = cub->textures.west.png_texture;
	}
	else if (cub->raycast.side)
	{
		if (cub->raycast.ray_dir.y < 0)
			t = cub->textures.north.png_texture;
		else
			t = cub->textures.south.png_texture;
	}
	return (t);
}


int get_rgb(t_color *color)
{
    return (color->r << 24 | color->g << 16 | color->b << 8 | 0xFF);
}

void load_text(t_cub *cub)
{
    cub->textures.north.png_texture = mlx_load_png(cub->textures.north.path);
    cub->textures.south.png_texture = mlx_load_png(cub->textures.south.path);
    cub->textures.east.png_texture = mlx_load_png(cub->textures.east.path);
    cub->textures.west.png_texture = mlx_load_png(cub->textures.west.path);
	cub->textures.ceil.png_texture = mlx_load_png(cub->textures.ceil.path);
	cub->textures.floor.png_texture = mlx_load_png(cub->textures.floor.path);
	cub->textures.door.png_texture = mlx_load_png(cub->textures.door.path);
    if (!cub->textures.north.png_texture || !cub->textures.south.png_texture || !cub->textures.east.png_texture || !cub->textures.west.png_texture ||
		!cub->textures.ceil.png_texture || !cub->textures.floor.png_texture || !cub->textures.door.png_texture)
        ft_error(cub, 1);
}

void clean_text(t_cub *cub)
{
    mlx_delete_texture(cub->textures.east.png_texture);
    mlx_delete_texture(cub->textures.west.png_texture);
    mlx_delete_texture(cub->textures.north.png_texture);
    mlx_delete_texture(cub->textures.south.png_texture);
}


void set_doors_path(t_cub *cub)
{
	cub->hidden_door_path[0] = "assets/doors/door-close.png";
	cub->hidden_door_path[1] = "assets/doors/door-open.png";
	cub->hidden_door_path[2] = NULL;
	// 
	cub->doors_path[0] = "assets/doors/bigdoor2.png";
	cub->doors_path[1] = "assets/doors/bigdoor3.png";
	cub->doors_path[2] = "assets/doors/bigdoor3.png";
	cub->doors_path[3] = "assets/doors/bigdoor6.png";
	cub->doors_path[4] = "assets/doors/bigdoor7.png";
	cub->doors_path[5] = NULL;
}

void build_doors(t_cub *cub)
{
	char **map;
	t_doors *new;

	map = cub->map.dup;	
	new = NULL;
	set_doors_path(cub);
	cub->close_hidden_png = mlx_load_png(cub->hidden_door_path[0]);
	cub->open_hidden_png = mlx_load_png(cub->hidden_door_path[1]);
	if (!cub->close_hidden_png || !cub->open_hidden_png)
		ft_error(cub, 1);
	for (int i = 0; map[i]; i++)
	{
		for (int j = 0; map[i][j]; j++)
		{
			if (map[i][j] == 'D')
			{
				if (cub->map.map[i][j] == 'P')
				{
					new = lst_new_door(NULL, j, i, SLIDE_UP);
					new->door = mlx_load_png(cub->doors_path[(i + j) % 5]);
					if (!new->door)
						ft_error(cub, 1);
					cub->doors = lst_add_door(&cub->doors, new);
				}
				else
				{
					new =  lst_new_door(NULL, j, i, HIDDEN);
					new->door = cub->close_hidden_png;
					if (!new->door)
						ft_error(cub, 1);
					cub->doors = lst_add_door(&cub->doors, new);
				}
			}
		}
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
	build_doors(&cub);
	// printf("%zu\n", lst_size(cub.doors));
	cub.mlx = mlx_init(WIDTH, HEIGHT, "cub3D", false);
	if (!cub.mlx)
		ft_error(&cub, 1);
	cub.map.height = arr_len(cub.map.dup);
	cub.minimap = mlx_new_image(cub.mlx, 200, 200);
	if (!cub.minimap)
		ft_error(&cub, 1);
	// mlx_get_monitor_size(0, &cub.width, &cub.height);
	// if (WIDTH > cub.width || HEIGHT > cub.height)
	// 	ft_exit("WIDTH || HEIGHT", &cub, 1);
    cub.img = mlx_new_image(cub.mlx, WIDTH, HEIGHT);
	if (!cub.img)
		ft_error(&cub, 1);
	mlx_image_to_window(cub.mlx, cub.img, 0, 0);
	mlx_image_to_window(cub.mlx, cub.minimap, 5, 5);
    mlx_loop_hook(cub.mlx, hooks, &cub);
    mlx_loop(cub.mlx);
    mlx_delete_image(cub.mlx, cub.img);
    clean_text(&cub);
    mlx_terminate(cub.mlx);
    clean_cub(&cub);
    return (0);
}
