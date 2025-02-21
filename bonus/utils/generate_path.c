# include "../../includes/cub3D_bonus.h"

void	generate_sprite_paths(t_cub *cub, char *path, int count)
{
	int	i;
	char	*temp;
	char	*temp1;

	i = 0;
	while (i < count)
	{
		temp = ft_itoa(i + 1);
		temp1 = ft_strjoin_v2(temp, ".png");
		cub->sprite_path[i] = ft_strjoin_v2(path, temp1);
		free(temp);
		free(temp1);
		i++;
	}
	cub->sprite_path[i] = NULL;
}

void	generate_shot_paths(t_cub *cub, char *path, int count, int j)
{
	int		i;
	char	*temp;
	char	*temp2;

	i = 0;
	while (i < count)
	{
		temp = ft_itoa(i + 1);
		temp2 = ft_strjoin_v2(temp, ".png");
		cub->shot[j].path[i] = ft_strjoin_v2(path, temp2);
		free(temp);
		free(temp2);
		i++;
	}
}

void	generate_reload_paths(t_cub *cub, char *path, int count)
{
	int		i;
	char	*temp;
	char	*temp2;

	i = 0;
	while (i < count)
	{
		temp = ft_itoa(i + 1);
		temp2 = ft_strjoin_v2(temp, ".png");
		cub->reload.path[i] = ft_strjoin_v2(path, temp2);
		free(temp);
		free(temp2);
		i++;
	}
}

void	generate_weapon_paths(t_cub *cub, char *path, int count, int j)
{
	int		i;
	char	*temp;
	char	*temp2;

	i = 1;
	while (i <= count)
	{
		temp = ft_itoa(i);
		temp2 = ft_strjoin_v2(temp, ".png");
		cub->weapon[j].path[i - 1] = ft_strjoin_v2(path, temp2);
		free(temp);
		free(temp2);
		i++;
	}
}

void	generate_move_paths(t_cub *cub, char *path, int count, int j)
{
	int		i;
	char	*temp;
	char	*temp2;

	i = 1;
	while (i <= count)
	{
		temp = ft_itoa(i);
		temp2 = ft_strjoin_v2(temp, ".png");
		cub->move[j].path[i - 1] = ft_strjoin_v2(path, temp2);
		free(temp);
		free(temp2);
		i++;
	}
}
