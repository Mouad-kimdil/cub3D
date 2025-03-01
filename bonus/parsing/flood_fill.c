/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:24:43 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:24:51 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

char	**dup_map(t_map *map)
{
	char	**dup_map;
	int		i;

	dup_map = malloc(sizeof(char *) * (arr_len(map->map) + 1));
	if (!dup_map)
		return (NULL);
	i = 0;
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

	ptr = malloc(sizeof(char) * (l + 1));
	if (!ptr)
		return (NULL);
	i = 0;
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

void	normalise_map(t_map *map)
{
	int		i;
	int		l;
	char	*tmp;

	i = 0;
	l = longest_len(map->dup);
	tmp = NULL;
	while (map->dup[i])
	{
		if (ft_strlen(map->dup[i]) != l)
		{
			tmp = normalise_line(map->dup[i], l);
			ft_free((void **)&map->dup[i]);
			map->dup[i] = tmp;
		}
		i++;
	}
}

int	is_valid_map(t_map *map)
{
	normalise_map(map);
	if (is_valid_helper(map))
		return (1);
	return (0);
}

void	flood_fill_recursive(t_map *map, int x, int y)
{
	if (!in_bounds(map, x, y))
		return ;
	if (map->dup[x][y] == '1' || map->dup[x][y] == 'V'
			|| map->dup[x][y] == 'B' || map->dup[x][y] == 'D')
		return ;
	if (map->dup[x][y] == '0' || map->dup[x][y] == 'F')
		map->dup[x][y] = 'V';
	if (map->dup[x][y] == 32 || map->dup[x][y] == '\t')
		map->dup[x][y] = 'B';
	if (map->dup[x][y] == 'P' || map->dup[x][y] == 'H')
		map->dup[x][y] = 'D';
	flood_fill_recursive(map, x - 1, y);
	flood_fill_recursive(map, x + 1, y);
	flood_fill_recursive(map, x, y - 1);
	flood_fill_recursive(map, x, y + 1);
}
