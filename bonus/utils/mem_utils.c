/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mem_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hamza <hamza@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/31 10:42:21 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/15 04:41:11 by hamza            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	ft_free(void **ptr)
{
	if (ptr && *ptr)
	{
		free(*ptr);
		*ptr = NULL;
	}
}

void	free_arr(void **arr)
{
	int	i;

	if (arr && *arr)
	{
		i = 0;
		while (arr[i])
		{
			ft_free((void **)&arr[i]);
			i++;
		}
		ft_free((void **)&arr);
	}
}

void	arr_free(char **str)
{
	int i = 0;
	if (str)
	{
		while (str[i])
		{
			free(str[i]);
			str[i] = NULL;
			i++;
		}
		free(str);
		str = NULL;
	}
}

void	clean_directions(t_cub *cub)
{
	ft_free((void **)&cub->direction.dir);
	ft_free((void **)&cub->direction.dir_x);
	ft_free((void **)&cub->direction.dir_y);
	ft_free((void **)&cub->direction.plane_x);
	ft_free((void **)&cub->direction.plane_y);
}

void	clean_texture(t_cub *cub)
{
	ft_free((void **)&cub->textures.north.path);
	ft_free((void **)&cub->textures.south.path);
	ft_free((void **)&cub->textures.west.path);
	ft_free((void **)&cub->textures.east.path);
	ft_free((void **)&cub->textures.ceil.path);
	ft_free((void **)&cub->textures.floor.path);
	if (cub->textures.east.png_texture)
		mlx_delete_texture(cub->textures.east.png_texture);
	if (cub->textures.west.png_texture)
    	mlx_delete_texture(cub->textures.west.png_texture);
	if (cub->textures.south.png_texture)
    	mlx_delete_texture(cub->textures.north.png_texture);
	if (cub->textures.south.png_texture)
    	mlx_delete_texture(cub->textures.south.png_texture);
	if (cub->textures.ceil.png_texture)
		mlx_delete_texture(cub->textures.ceil.png_texture);
	if (cub->textures.floor.png_texture)
		mlx_delete_texture(cub->textures.floor.png_texture);
}

void	clean_weapons(t_cub *cub)
{
	int	i;
	int	j;

	i = 0;
	while (i < 2)
	{
		j = 0;
		while (j < cub->weapon[i].num_of_frames)
		{
			ft_free((void **)&cub->weapon[i].path[j]);
			if (cub->weapon[i].frames[j])
				mlx_delete_texture(cub->weapon[i].frames[j]);
			j++;
		}
		i++;
	}
}

void	clean_move(t_cub *cub)
{
	int	i;
	int	j;

	i = 0;
	while (i < 2)
	{
		j = 0;
		while (j < cub->move[i].num_of_frames)
		{
			ft_free((void **)&cub->move[i].path[j]);
			if (cub->move[i].frames[j])
				mlx_delete_texture(cub->move[i].frames[j]);
			j++;
		}
		i++;
	}
}

void	clean_shot(t_cub *cub)
{
	int	i;
	int	j;

	i = 0;
	while (i < 2)
	{
		j = 0;
		while (j < cub->shot[i].num_of_frames)
		{
			ft_free((void **)&cub->shot[i].path[j]);
			if (cub->shot[i].frames[j])
				mlx_delete_texture(cub->shot[i].frames[j]);
			j++;
		}
		i++;
	}
}

void	free_line(char  **line)
{
	if (line)
	{
		free(*line);
		*line = NULL;
	}
}

void	clean_reload(t_cub *cub)
{
	int	i;

	i = 0;
	while (i < cub->reload.num_of_frames)
	{
		ft_free((void **)&cub->reload.path[i]);
		if (cub->reload.frames[i])
			mlx_delete_texture(cub->reload.frames[i]);
		i++;
	}
}

void	clean_game(t_cub *cub)
{
	pthread_mutex_destroy(&cub->game.load_mutex);
	ft_free((void **)&cub->game.path);
	if (cub->game.tex)
		mlx_delete_texture(cub->game.tex);
}

void	clean_sprites(t_cub *cub)
{
	int	i;

	i = 0;
	while (i < 2)
	{
		ft_free((void **)&cub->hands[i].path);
		if (cub->hands[i].tex)
			mlx_delete_texture(cub->hands[i].tex);
		i++;
	}
	clean_weapons(cub);
	clean_move(cub);
	clean_reload(cub);
	clean_game(cub);
}

void	clean_doors(t_cub *cub)
{
	t_doors *tmp;
	if (cub->open_hidden_png)
		mlx_delete_texture(cub->open_hidden_png);
	if (cub->close_hidden_png)
		mlx_delete_texture(cub->close_hidden_png);
	tmp = cub->doors;
	while (tmp)
	{
		if (tmp->door && tmp->type == SLIDE_UP)
			mlx_delete_texture(tmp->door);
		if (tmp->door && tmp->type == SPRITE)
			mlx_delete_texture(tmp->sprite.text);
		tmp = tmp->next;
	}
}

void	clean_path(t_cub *cub)
{
	int	i;

	i = 0;
	while (cub->sprite_path[i])
	{
		ft_free((void **)&cub->sprite_path[i]);
		i++;
	}
}

void	clean_cub(t_cub *cub)
{
	if (cub->map.fd >= 0)
		close(cub->map.fd);
	arr_free(cub->map.map);
	arr_free(cub->map.dup);
	free_line(&cub->map.line);
	clean_directions(cub);
	clean_texture(cub);
	clean_doors(cub);
	clean_shot(cub);
	rays_clear(cub->doors);
	doors_clear(cub->doors);
	clean_sprites(cub);
	clean_path(cub);
}

void	*ft_memset(void *str, int c, size_t n)
{
	unsigned char	*s;
	size_t			i;

	i = 0;
	s = (unsigned char *)str;
	while (i < n)
	{
		s[i] = (unsigned char)c; 
		i++;
	}
	return (str);
}
