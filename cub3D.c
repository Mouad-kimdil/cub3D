#include "cub3D.h"

int		map_len(t_cube *cub)
{
	int		count;
	char	*line;

	count = 0;
	while ((line = get_next_line(cub->fd)))
	{
		free(line);
		count++;
	}
	return (count);
}

char	**read_map(char **av, t_cube *cub)
{
	int		len;
	char	**map;
	int		i;

	cub->fd = open(av[1], O_RDONLY, 0644);
	if (!cub->fd)
		return (ft_exit("failed to open file\n"), NULL);
	len = map_len(cub);
	close(cub->fd);
	cub->fd = open(av[1], O_RDONLY, 0644);
	if (!cub->fd)
		return (ft_exit("failed to open file\n"), NULL);
	map = malloc(sizeof(char *) * (len + 1));
	if (!map)
		return (ft_exit("failed to allocate region\n"), NULL);
	i = 0;
	while ((map[i] = get_next_line(cub->fd)))
		i++;
	map[i] = NULL;
	return (map);
}

void	cal_len(int *map_height, int *map_width, t_cube *cub)
{
	int	row_len;

	while (cub->mapp[*map_height])
	{
		row_len = 0;
		while (cub->mapp[*map_height][row_len])
			row_len++;
		if (row_len > *map_width)
			*map_width = row_len;
		(*map_height)++;
	}
}

int	tile_size(int map_height, int map_width)
{
	int	tile_size_w;
	int	tile_size_h;
	int	tile_size;

	tile_size_w = (WIDTH * 0.8) / map_width;
	tile_size_h = (HEIGHT * 0.8) / map_height;
	tile_size = tile_size_h;
	if (tile_size_w < tile_size_h)
		tile_size = tile_size_w;
	if (tile_size < 10)
		tile_size = 10;
	if (tile_size > 30)
		tile_size = 30;
	return tile_size;
}

void draw_map(t_cube *cub)
{
    int map_height;
    int map_width;
    int x;
    int y;

    map_height = 0;
    map_width = 0;
    cal_len(&map_height, &map_width, cub);
    cub->tile_size = tile_size(map_height, map_width);
    cub->offset_x = (WIDTH - (map_width * cub->tile_size)) / 2;
    cub->offset_y = (HEIGHT - (map_height * cub->tile_size)) / 2;
    y = 0;
    while (cub->mapp[y])
    {
        x = 0;
        while (cub->mapp[y][x])
        {
            cub->pixel_x = cub->offset_x + (x * cub->tile_size);
            cub->pixel_y = cub->offset_y + (y * cub->tile_size);
            for (int i = 0; i < cub->tile_size; i++)
            {
                for (int j = 0; j < cub->tile_size; j++)
                {
                    if (cub->pixel_x + i < WIDTH && cub->pixel_y + j < HEIGHT)
                    {
                        if (y == (int)cub->player_y && x == (int)cub->player_x)
                            mlx_put_pixel(cub->img, cub->pixel_x + i, cub->pixel_y + j, 0xFF0000);
                        else if (cub->mapp[y][x] == '1')
                            mlx_put_pixel(cub->img, cub->pixel_x + i, cub->pixel_y + j, 0xFF00FF);
                        else if (cub->mapp[y][x] == '0' || cub->mapp[y][x] == 'N')
                            mlx_put_pixel(cub->img, cub->pixel_x + i, cub->pixel_y + j, 0xFFFFFF);
                    }
                }
            }
            x++;
        }
        y++;
    }
}

void	find_player(t_cube	*cub)
{
	int	y;
	int	x;

	y = 0;
	while (cub->mapp[y])
	{
		x = 0;
		while (cub->mapp[y][x])
		{
			if (cub->mapp[y][x] == 'N')
			{
				cub->player_y = y;
				cub->player_x = x;
				return ;
			}
			x++;
		}
		y++;
	}
}

void	hooks(void *param)
{
	t_cube	*cub;

	cub = (t_cube *)param;
	float	new_x = cub->player_x;
	float	new_y = cub->player_y;

	cub = (t_cube *)param;
	if (mlx_is_key_down(cub->mlx, MLX_KEY_W))
	    new_y -= cub->move_speed;
    if (mlx_is_key_down(cub->mlx, MLX_KEY_S))
        new_y += cub->move_speed;
    if (mlx_is_key_down(cub->mlx, MLX_KEY_A))
        new_x -= cub->move_speed;
    if (mlx_is_key_down(cub->mlx, MLX_KEY_D))
        new_x += cub->move_speed;
    if (cub->mapp[(int)new_y][(int)new_x] != '1')
    {
        cub->player_x = new_x;
        cub->player_y = new_y;
    }
    mlx_delete_image(cub->mlx, cub->img);
    cub->img = mlx_new_image(cub->mlx, WIDTH, HEIGHT);
    draw_map(cub);
    mlx_image_to_window(cub->mlx, cub->img, 0, 0);
}

void	exit_fun(void *param)
{
	t_cube	*cub;

	cub = (t_cube *) param;
	if (mlx_is_key_down(cub->mlx, MLX_KEY_ESCAPE))
	{
		mlx_close_window(cub->mlx);
		exit(EXIT_SUCCESS);
	}
}

int main(int ac, char **av)
{
        t_cub cub;

	if (ac != 2)
		return (ft_putstr_fd("Usage: ./cub3D file.cub\n", 2), 1);
	cub.mapp = read_map(av, &cub);
	cub.mlx = mlx_init(WIDTH, HEIGHT, "cub3D", true);
	if (!cub.mlx)
		return (ft_putstr_fd("failed to intialize mlx pointer\n", 2), 1);
	cub.img = mlx_new_image(cub.mlx, WIDTH, HEIGHT);
	if (!cub.img)
		return (ft_putstr_fd("failed to intialize img pointer\n", 2), 1);
	cub.move_speed = 0.17;
	find_player(&cub);
	draw_map(&cub);
	mlx_image_to_window(cub.mlx, cub.img, 0, 0);
	mlx_loop_hook(cub.mlx, hooks, &cub);
	mlx_loop_hook(cub.mlx, exit_fun, &cub);
	mlx_loop(cub.mlx);
	return (0);
}
