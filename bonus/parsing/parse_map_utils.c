/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:25:12 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:25:13 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

int	in_bounds(t_map *map, int x, int y)
{
	return (x >= 0 && y >= 0 && x < arr_len(map->dup)
		&& y < ft_strlen(map->dup[x]));
}

int	ft_cond(char **map, int i, int j)
{
	if (i > 0 && (map[i - 1][j] == '*' || map[i - 1][j] == 'B'))
		return (1);
	if (j > 0 && (map[i][j - 1] == '*' || map[i][j - 1] == 'B'))
		return (1);
	if (map[i][j + 1] == '*' || map[i][j + 1] == 'B')
		return (1);
	if (map[i + 1] && (map[i + 1][j] == '*' || map[i + 1][j] == 'B'))
		return (1);
	return (0);
}

int	is_player(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

int	is_player_way(char c)
{
	return (is_player(c) || c == 'V');
}

int	door_cond(char **map, int i, int j)
{
	if ((i > 0 && is_player_way(map[i - 1][j])) && (map[i + 1]
			&& is_player_way(map[i + 1][j])))
	{
		if ((j > 0 && map[i][j - 1] == '1') && (map[i][j + 1] == '1'))
			return (0);
	}
	if ((j > 0 && is_player_way(map[i][j - 1]))
		&& (is_player_way(map[i][j + 1])))
	{
		if ((i > 0 && map[i - 1][j] == '1')
			&& (map[i + 1] && map[i + 1][j] == '1'))
			return (0);
	}
	return (1);
}
