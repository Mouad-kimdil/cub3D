/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mem_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/31 10:42:21 by hel-asli          #+#    #+#             */
/*   Updated: 2025/01/06 11:28:08 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	arr_free(char **str)
{
	int i = 0;
	if (str)
	{
		while (str[i])
		{
			free(str[i]);
			i++;
		}
		free(str);
	}
}

void	clean_directions(t_cub *cub)
{
	free(cub->direction.dir);
	free(cub->direction.dir_x);
	free(cub->direction.dir_y);
	free(cub->direction.plane_x);
	free(cub->direction.plane_y);
}

void	clean_cub(t_cub *cub)
{
	if (cub->map.fd >= 0)
		close(cub->map.fd);
	free(cub->textures.north.path);
	free(cub->textures.south.path);
	free(cub->textures.west.path);
	free(cub->textures.east.path);
	free(cub->textures.ceil.path);
	free(cub->textures.floor.path);
	free(cub->textures.door.path);
	arr_free(cub->map.map);
	arr_free(cub->map.dup);
	free_line(&cub->map.line);
	clean_directions(cub);
}

void	free_line(char  **line)
{
	if (line)
	{
		free(*line);
		*line = NULL;
	}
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
