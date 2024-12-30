#include "cub3D.h"

int map_len(t_cube *cub)
{
	int count = 0;
	char *line;

	while ((line = get_next_line(cub->fd)))
	{
		free(line);
		count++;
	}
	return count;
}

char	**read_map(char **av, t_cube *cub)
{
	int		len;
	char	**map;
	int		i;

	cub->fd = open(av[1], O_RDONLY);
	if (cub->fd < 0)
		return (ft_exit("failed to open file\n"), NULL);
	len = map_len(cub);
	close(cub->fd);
	cub->fd = open(av[1], O_RDONLY);
	if (cub->fd < 0)
		return (ft_exit("failed to open file\n"), NULL);
	map = malloc(sizeof(char *) * (len + 1));
	if (!map)
		return (ft_exit("failed to allocate memory\n"), NULL);
	i = 0;
	while ((map[i] = get_next_line(cub->fd)))
		i++;
	map[i] = NULL;
	close(cub->fd);
	return (map);
}

void	set_player_dir(t_cube *cub, char dir, int x, int y, t_dir *dire)
{
	int	i;

	cub->pos_x = x + 0.5;
	cub->pos_y = y + 0.5;
	cub->mapp[y][x] = '0';
	i = 0;
	while (i < 4)
	{
		if (dir == dire->dir[i])
		{
			cub->dir_x = dire->dir_x[i];
			cub->dir_y = dire->dir_y[i];
			cub->plane_x = dire->plane_x[i];
			cub->plane_y = dire->plane_y[i];
			break ;
		}
		i++;
	}
}

int	find_player(t_cube *cub, t_dir *direction)
{
	int		x;
	int		y;
	char	dir;

	y = 0;
	while (cub->mapp[y])
	{
		x = 0;
		while (cub->mapp[y][x])
		{
			dir	= cub->mapp[y][x];
			if (dir == 'N' || dir == 'S' || dir == 'E' || dir == 'W')
				return (set_player_dir(cub, dir, x, y, direction), 0);
			x++;
		}
		y++;
	}
	return (1);
}

void raycast(t_cube *cub)
{
	int	ray;
	int	y;

	ray = 0;
	while (ray < WIDTH)
	{
		cub->camera_x = 2 * ray / (float)WIDTH - 1;
		cub->ray_dir_x = cub->dir_x + cub->plane_x * cub->camera_x;
		cub->ray_dir_y = cub->dir_y + cub->plane_y * cub->camera_x;
		cub->map_x = (int)cub->pos_x;
		cub->map_y = (int)cub->pos_y;
		cub->delta_dist_x = sqrt(1 + (cub->ray_dir_y * cub->ray_dir_y) / (cub->ray_dir_x * cub->ray_dir_x));
		cub->delta_dist_y = sqrt(1 + (cub->ray_dir_x * cub->ray_dir_x) / (cub->ray_dir_y * cub->ray_dir_y));
		cub->hit = 0;
		int side;
		if (cub->ray_dir_x < 0)
		{
			cub->step_x = -1;
			cub->side_dist_x = (cub->pos_x - cub->map_x) * cub->delta_dist_x;
		}
		else
		{
			cub->step_x = 1;
			cub->side_dist_x = (cub->map_x + 1.0 - cub->pos_x) * cub->delta_dist_x;
		}
		if (cub->ray_dir_y < 0)
		{
			cub->step_y = -1;
			cub->side_dist_y = (cub->pos_y - cub->map_y) * cub->delta_dist_y;
		}
		else
		{
			cub->step_y = 1;
			cub->side_dist_y = (cub->map_y + 1.0 - cub->pos_y) * cub->delta_dist_y;
		}
		while (!cub->hit)
		{
			if (cub->side_dist_x < cub->side_dist_y)
			{
				cub->side_dist_x += cub->delta_dist_x;
				cub->map_x += cub->step_x;
				side = 0;
			}
			else
			{
				cub->side_dist_y += cub->delta_dist_y;
				cub->map_y += cub->step_y;
				side = 1;
			}
			if (cub->mapp[cub->map_y][cub->map_x] == '1')
				cub->hit = 1;
		}
		if (side == 0)
			cub->perp_wall_dist = (cub->map_x - cub->pos_x + (1 - cub->step_x) / 2) / cub->ray_dir_x;
		else
			cub->perp_wall_dist = (cub->map_y - cub->pos_y + (1 - cub->step_y) / 2) / cub->ray_dir_y;
		cub->line_height = (int)(HEIGHT / cub->perp_wall_dist);
		cub->draw_start = -cub->line_height / 2 + HEIGHT / 2;
		if (cub->draw_start < 0)
			cub->draw_start = 0;
		cub->draw_end = cub->line_height / 2 + HEIGHT / 2;
		if (cub->draw_end >= HEIGHT)
			cub->draw_end = HEIGHT - 1;
		
		cub->color = 0xFFFFFF;
		if (side == 1)
			cub->color = 0xAAAAAA;
		y = cub->draw_start;
		while (y < cub->draw_end)
		{
			mlx_put_pixel(cub->img, ray, y, cub->color);
			y++;
		}
		ray++;
	}
}

void	clear_screan(t_cube *cub)
{
	int	x;
	int	y;

	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			mlx_put_pixel(cub->img, x, y, 0x000000);
			x++;
		}
		y++;
	}
}

void	hooks(void *param)
{
	t_cube	*cub;
	float   old_dir_x;
	float   old_plane_x;

	cub = (t_cube *)param;
	clear_screan(cub);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_ESCAPE))
	{
		mlx_close_window(cub->mlx);
		exit(EXIT_SUCCESS);
	}
	if (mlx_is_key_down(cub->mlx, MLX_KEY_W))
	{
		if (cub->mapp[(int)(cub->pos_y)][(int)(cub->pos_x + cub->dir_x * cub->move_speed)] != '1')
			cub->pos_x += cub->dir_x * cub->move_speed;
		if (cub->mapp[(int)(cub->pos_y + cub->dir_y * cub->move_speed)][(int)(cub->pos_x)] != '1')
			cub->pos_y += cub->dir_y * cub->move_speed;
	}
	if (mlx_is_key_down(cub->mlx, MLX_KEY_S))
	{
		if (cub->mapp[(int)(cub->pos_y)][(int)(cub->pos_x - cub->dir_x * cub->move_speed)] != '1')
			cub->pos_x -= cub->dir_x * cub->move_speed;
		if (cub->mapp[(int)(cub->pos_y - cub->dir_y * cub->move_speed)][(int)(cub->pos_x)] != '1')
			cub->pos_y -= cub->dir_y * cub->move_speed;
	}
	if (mlx_is_key_down(cub->mlx, MLX_KEY_RIGHT))
	{
		old_dir_x = cub->dir_x;	
		cub->dir_x = cub->dir_x * cos(cub->rot_speed) - cub->dir_y * sin(cub->rot_speed);
		cub->dir_y = old_dir_x * sin(cub->rot_speed) + cub->dir_y * cos(cub->rot_speed);
		old_plane_x = cub->plane_x;
		cub->plane_x = cub->plane_x * cos(cub->rot_speed) - cub->plane_y * sin(cub->rot_speed);
		cub->plane_y = old_plane_x * sin(cub->rot_speed) + cub->plane_y * cos(cub->rot_speed);
	}
	if (mlx_is_key_down(cub->mlx, MLX_KEY_LEFT))
	{
		old_dir_x = cub->dir_x;
		cub->dir_x = cub->dir_x * cos(-cub->rot_speed) - cub->dir_y * sin(-cub->rot_speed);
		cub->dir_y = old_dir_x * sin(-cub->rot_speed) + cub->dir_y * cos(-cub->rot_speed);
		old_plane_x = cub->plane_x;
		cub->plane_x = cub->plane_x * cos(-cub->rot_speed) - cub->plane_y * sin(-cub->rot_speed);
		cub->plane_y = old_plane_x * sin(-cub->rot_speed) + cub->plane_y * cos(-cub->rot_speed);
	}
	if (mlx_is_key_down(cub->mlx, MLX_KEY_A))
	{
		if (cub->mapp[(int)(cub->pos_y)][(int)(cub->pos_x - cub->plane_x * cub->move_speed)] != '1')
			cub->pos_x -= cub->plane_x * cub->move_speed;
		if (cub->mapp[(int)(cub->pos_y - cub->plane_y * cub->move_speed)][(int)(cub->pos_x)] != '1')
			cub->pos_y -= cub->plane_y * cub->move_speed;
	}
	if (mlx_is_key_down(cub->mlx, MLX_KEY_D))
	{
		if (cub->mapp[(int)(cub->pos_y)][(int)(cub->pos_x + cub->plane_x * cub->move_speed)] != '1')
			cub->pos_x += cub->plane_x * cub->move_speed;
		if (cub->mapp[(int)(cub->pos_y + cub->plane_y * cub->move_speed)][(int)(cub->pos_x)] != '1')
			cub->pos_y += cub->plane_y * cub->move_speed;
	}
	raycast(cub);
	mlx_image_to_window(cub->mlx, cub->img, 0, 0);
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

void	set_direction(t_dir *direction)
{
	direction->dir = ft_strdup("NSEW");
	direction->dir_x = set_val(0, 0, 1, -1);
	direction->dir_y = set_val(-1, 1, 0, 0);
	direction->plane_x = set_val(0.66, -0.66, 0, 0);
	direction->plane_y = set_val(0, 0, 0.66, -0.66);
}

int main(int ac, char **av)
{
	t_cube	cub;
	t_dir	dir;

	if (ac != 2)
		return (ft_putstr_fd("Usage: ./cub3D file.cub\n", 2), 1);
	cub.mapp = read_map(av, &cub);
	set_direction(&dir);
	if (find_player(&cub, &dir))
		return (1);
	cub.mlx = mlx_init(WIDTH, HEIGHT, "cub3D", true);
	if (!cub.mlx)
		return (ft_putstr_fd("failed to initialize mlx pointer\n", 2), 1);
	cub.img = mlx_new_image(cub.mlx, WIDTH, HEIGHT);
	if (!cub.img)
		return (ft_putstr_fd("failed to initialize img pointer\n", 2), 1);
	cub.move_speed = 0.15;
	cub.rot_speed = 0.1;
	mlx_image_to_window(cub.mlx, cub.img, 0, 0);
	mlx_loop_hook(cub.mlx, hooks, &cub);
	mlx_loop(cub.mlx);
	return (0);
}
