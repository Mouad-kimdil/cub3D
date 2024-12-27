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
	map = malloc(sizeof(char *) * len + 1);
	if (!map)
		return (ft_exit("failed to allocate region\n"), NULL);
	i = 0;
	while ((map[i] = get_next_line(cub->fd)))
		i++;
	map[i] = NULL;
	return (map);
}

//void	draw_map(t_cube *cub)
//{
//	int	x;
//	int	y;

//	x = 0;
//	while (x < HEIGHT)
//	{
//		y = 0;
//		while (y < WIDTH)
//		{
//			if (cub->mapp[])
//		}
//	}
//}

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
	t_cube	cub;

	if (ac != 2)
		return (ft_putstr_fd("Usage: ./cub3D file.cub\n", 2), 1);
	cub.mapp = read_map(av, &cub);
	for (int i = 0; cub.mapp[i]; i++)
		printf("%s", cub.mapp[i]);
	cub.mlx = mlx_init(800, 800, "cub3D", true);
	if (!cub.mlx)
		return (ft_putstr_fd("failed to intialize mlx pointer\n", 2), 1);
	cub.img = mlx_new_image(cub.mlx, 800, 800);
	if (!cub.img)
		return (ft_putstr_fd("failed to intialize img pointer\n", 2), 1);
	//draw_map(&cub);
	mlx_loop_hook(cub.mlx, exit_fun, &cub);
	mlx_loop(cub.mlx);
	return (0);
}
