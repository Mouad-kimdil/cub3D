#include "cub3D.h"


char	**read_map(char **av, t_cube *cub)
{
	char	*buffer;
	int		line;

	cub->fd = open(av[1], O_RDONLY, 0644);
	if (!cub->fd)
		return (ft_putstr_fd("failed to open file\n", 2), NULL);
	line = 1;
	while (line)
	{
		line = read(cub->fd, buffer, BUFFER_SIZE);
		if (line == -1)
			return (ft_putstr_fd("failed to read from fd\n", 2), NULL);
	}
	printf("%s\n", buffer);
	return NULL;
}

int main(int ac, char **av)
{
	t_cube	cub;

	if (ac != 2)
		return (ft_putstr_fd("Usage: ./cub3D file.cub\n", 2), 1);
	cub.mapp = read_map(av, &cub);
	cub.mlx = mlx_init(800, 800, "cub3D", true);
	if (!cub.mlx)
		return (ft_putstr_fd("failed to intialize mlx pointer\n", 2), 1);
	cub.img = mlx_new_image(cub.mlx, 800, 800);
	if (!cub.img)
		return (ft_putstr_fd("failed to intialize img pointer\n", 2), 1);
	return (0);
}
