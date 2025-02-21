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

void	free_line(char **line)
{
	if (line)
	{
		free(*line);
		*line = NULL;
	}
}

void	clean_doors(t_cub *cub)
{
	t_doors	*tmp;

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
	string_free(cub->map.map);
	string_free(cub->map.dup);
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
