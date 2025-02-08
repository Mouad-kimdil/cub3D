/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 23:15:36 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/02 18:01:57 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3D_bonus.h"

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

	y = 0;
    cub->player.move_speed = 0.1;
    cub->player.rot_speed = 0.1;
	while (cub->map.map[y])
	{
		x = 0;
		while (cub->map.map[y][x])
		{
			dir	= cub->map.map[y][x];
			if (dir == 'N' || dir == 'S' || dir == 'E' || dir == 'W')
				set_player_dir(cub, dir, x, y);
            if (dir == 'F')
			{
				cub->sprite.x = x + 0.5;
				cub->sprite.y = y + 0.5;
			}
			x++;
		}
		y++;
	}
}


mlx_texture_t *chose_texture(t_cub *cub)
{
	mlx_texture_t *t;

	t = NULL;
	if (cub->raycast.side == HIT_VER)
	{
		if (cub->raycast.ray_dir.x > 0)
			t = cub->textures.east.png_texture;
		else
			t = cub->textures.west.png_texture;
	}
	else if (cub->raycast.side == HIT_HOR)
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

void	load_essential(t_cub *cub)
{
	cub->textures.north.png_texture = mlx_load_png(cub->textures.north.path);
    cub->textures.south.png_texture = mlx_load_png(cub->textures.south.path);
    cub->textures.east.png_texture = mlx_load_png(cub->textures.east.path);
    cub->textures.west.png_texture = mlx_load_png(cub->textures.west.path);
	cub->textures.ceil.png_texture = mlx_load_png(cub->textures.ceil.path);
	cub->textures.floor.png_texture = mlx_load_png(cub->textures.floor.path);
	cub->sprite.text = mlx_load_png(cub->sprite.path);
	cub->game.tex = mlx_load_png(cub->game.path);
	cub->hands[0].tex = mlx_load_png(cub->hands[0].path);
	cub->hands[1].tex = mlx_load_png(cub->hands[1].path);
	cub->hands[2].tex = mlx_load_png(cub->hands[2].path);
	for (int i = 0; i < 3; i++)
	{
		if (!cub->hands[i].tex)
			ft_error(cub, 1);
	}
    if (!cub->textures.north.png_texture || !cub->textures.south.png_texture || !cub->textures.east.png_texture || !cub->textures.west.png_texture ||
		!cub->textures.ceil.png_texture || !cub->textures.floor.png_texture || !cub->sprite.text || !cub->game.tex)
        	ft_error(cub, 1);
}

void	*routine(void *arg)
{
	t_cub	*cub;
	int		i;
	int		j;
	int		x;

	cub = (t_cub *)arg;
	i = -1;
	while (++i < 3)
	{
		j = -1;
		while (++j < cub->weapon[i].num_of_frames)
		{
			cub->weapon[i].frames[j] = mlx_load_png(cub->weapon[i].path[j]);
			if (!cub->weapon[i].frames[j])
				ft_error(cub, 1);
		}
		cub->weapon[i].tex = cub->weapon[i].frames[0];
		j = -1;
		while (++j < cub->move[i].num_of_frames)
		{
			cub->move[i].frames[j] = mlx_load_png(cub->move[i].path[j]);
			if (!cub->move[i].frames[j])
				ft_error(cub, 1);
		}
		j = -1;
		while (++j < cub->reload.num_of_frames)
		{
			cub->reload.frames[j] = mlx_load_png(cub->reload.path[j]);
			if (!cub->reload.frames[j])
				ft_error(cub, 1);
		}
		cub->move[i].tex = cub->move[i].frames[0];
		cub->reload.tex = cub->reload.frames[0];
	}
	x = -1;
	while (++x < 2)
	{
		j = -1;
		while (++j < cub->shot[x].num_of_frames)
		{
			cub->shot[x].frames[j] = mlx_load_png(cub->shot[x].path[j]);
			if (!cub->shot[x].frames[j])
				ft_error(cub, 1);
		}
		cub->shot[x].tex = cub->shot[x].frames[0];
	}
	pthread_mutex_lock(&cub->game.load_mutex);
	cub->game.loading_complete = 1;
	pthread_mutex_unlock(&cub->game.load_mutex);
	return (NULL);
}

void	load_background(t_cub *cub)
{
	if (pthread_create(&cub->game.thread, NULL, routine, cub) != 0)
		ft_error(cub, 1);
	pthread_detach(cub->game.thread);
}

void load_text(t_cub *cub)
{
	pthread_mutex_init(&cub->game.load_mutex, NULL);
	cub->game.loading_complete = 0;
	load_essential(cub);
	load_background(cub);
}

void clean_text(t_cub *cub)
{
	int	i;
	int	j;

    mlx_delete_texture(cub->textures.east.png_texture);
    mlx_delete_texture(cub->textures.west.png_texture);
    mlx_delete_texture(cub->textures.north.png_texture);
    mlx_delete_texture(cub->textures.south.png_texture);
	mlx_delete_texture(cub->sprite.text);
	free(cub->sprite.path);
	i = 0;
	j = 0;
	while (j < 3)
	{
		while (i < cub->weapon[j].num_of_frames)
		{
			mlx_delete_texture(cub->weapon[j].frames[i]);
			free(cub->weapon[j].path[i]);
			i++;
		}
		mlx_delete_texture(cub->hands[j].tex);
		free(cub->hands[j].path);
		j++;
	}
}

void set_doors_path(t_cub *cub)
{
	cub->hidden_door_path[0] = "assets/doors/door-close.png";
	cub->hidden_door_path[1] = "assets/doors/door-open.png";
	cub->hidden_door_path[2] = NULL;
	cub->doors_path[0] = "assets/doors/babnaslghiwan.png";
	cub->doors_path[1] = "assets/doors/babnaslghiwan.png";
	cub->doors_path[2] = "assets/doors/babnaslghiwan.png";
	cub->doors_path[3] = "assets/doors/babnaslghiwan.png";
	cub->doors_path[4] = "assets/doors/babnaslghiwan.png";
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
    t_cub 				cub;

    basic_parse(&cub, ac, av);
    read_map(&cub);
    parse_map_content(&cub);
    set_direction(&cub);
    find_player(&cub);
	init_sprite_v1(&cub);
	init_sptite_v2(&cub);
	init_sprite_v3(&cub);
    load_text(&cub);
	build_doors(&cub);
	cub.mlx = mlx_init(WIDTH, HEIGHT, "cub3D", false);
	if (!cub.mlx)
		ft_error(&cub, 1);
	cub.map.height = arr_len(cub.map.dup);
	cub.minimap = mlx_new_image(cub.mlx, 200, 200);
	if (!cub.minimap)
		ft_error(&cub, 1);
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
