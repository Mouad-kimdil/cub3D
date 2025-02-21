/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:24:54 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:24:55 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

int	check_texture(t_map *map)
{
	char	*texts[5];
	int		i;
	int		fd;

	texts[0] = map->north_texture;
	texts[1] = map->south_texture;
	texts[2] = map->west_texture;
	texts[3] = map->east_texture;
	texts[4] = NULL;
	i = 0;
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

int	count_char(char *str)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (str[i])
	{
		if (str[i] == 'N' || str[i] == 'S' || str[i] == 'E' || str[i] == 'W')
			j++;
		i++;
	}
	return (j);
}

int	check_map(t_map *map)
{
	int	i;
	int	p;
	int	l;

	i = -1;
	p = 0;
	l = arr_len(map->map);
	while (map->map[++i])
	{
		if (map->map[i][ft_strlen(map->map[i]) - 1] == '\n')
			map->map[i][ft_strlen(map->map[i]) - 1] = '\0';
		if (empty_line(map->map[i]))
			return (1);
		if ((i == 0 || i == l - 1)
			&& (!only_one(map->map[0]) || !only_one(map->map[l - 1])))
			return (1);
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

int	longest_len(char **map)
{
	int	i;
	int	l;
	int	m;

	i = 0;
	l = 0;
	m = 0;
	while (map[i])
	{
		l = ft_strlen(map[i]);
		if (l > m)
			m = l;
		i++;
	}
	return (m);
}
