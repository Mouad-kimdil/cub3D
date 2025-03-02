/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/28 05:02:20 by hel-asli          #+#    #+#             */
/*   Updated: 2025/03/02 00:13:32 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D.h"

int	check_texture(t_cub *cub)
{
	char	*texts[5];
	int		i;
	int		fd;

	i = 0;
	texts[0] = cub->textures.north.path;
	texts[1] = cub->textures.south.path;
	texts[2] = cub->textures.west.path;
	texts[3] = cub->textures.east.path;
	texts[4] = NULL;
	while (texts[i])
	{
		fd = open(texts[i], O_RDONLY);
		if (fd == -1)
		{
			return (1);
		}
		close(fd);
		i++;
	}
	return (0);
}

int	check_boundries(char *line)
{
	int		l;
	char	*a;
	char	*b;

	l = ft_strlen(line);
	a = line;
	b = line + l -1;
	while (a && *a && ft_is_space(*a))
		a++;
	while (b && *b && ft_is_space(*b))
		b--;
	if (*a == '1' && *b == '1')
		return (0);
	return (1);
}

int	check_map(t_map *map)
{
	int	i;
	int	p;
	int	l;

	(1) && (i = -1, p = 0, l = arr_len(map->map));
	while (map->map[++i])
	{
		if (map->map[i][ft_strlen(map->map[i]) - 1] == '\n')
			map->map[i][ft_strlen(map->map[i]) - 1] = '\0';
		if (empty_line(map->map[i]))
			return (1);
		if (i == 0 || i == l - 1)
		{
			if (!only_one(map->map[0]) || !only_one(map->map[l - 1]))
				return (1);
		}
		else if (check_boundries(map->map[i]))
			return (1);
		p += count_char(map->map[i]);
		if (p > 1)
			return (1);
	}
	if (p == 0)
		return (1);
	return (0);
}

char	**dup_map(t_map *map)
{
	char	**dup_map;
	int		i;

	i = 0;
	dup_map = malloc(sizeof(char *) * (arr_len(map->map) + 1));
	if (!dup_map)
		return (NULL);
	while (map->map[i])
	{
		dup_map[i] = ft_strdup(map->map[i]);
		if (!dup_map[i])
			return (NULL);
		i++;
	}
	dup_map[i] = NULL;
	return (dup_map);
}

char	*normalise_line(char *str, size_t l)
{
	char	*ptr;
	size_t	i;

	i = 0;
	ptr = malloc(sizeof(char) * (l + 1));
	if (!ptr)
		return (NULL);
	while (str[i])
	{
		ptr[i] = str[i];
		i++;
	}
	while (i < l)
	{
		ptr[i] = '*';
		i++;
	}
	ptr[i] = '\0';
	return (ptr);
}
