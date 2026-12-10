/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:25:04 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:25:20 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

int	space_count(char *str)
{
	int	i;

	i = 0;
	while (str[i] && ft_is_space(str[i]))
		i++;
	return (i);
}

int	player_check(char **map, int i, int j)
{
	if (i > 0 && (map[i - 1][j] == 'B' || map[i - 1][j] == '*'))
		return (1);
	if (map[i + 1] && (map[i + 1][j] == 'B' || map[i + 1][j] == '*'))
		return (1);
	if (j > 0 && (map[i][j - 1] == 'B' || map[i][j - 1] == '*'))
		return (1);
	if (map[i][j + 1] == 'B' || map[i][j + 1] == '*')
		return (1);
	return (0);
}

int	is_valid_helper(t_map *map)
{
	int	i;
	int	j;

	i = 0;
	while (map->dup[i])
	{
		j = 0;
		while (map->dup[i][j])
		{
			if (map->dup[i][j] == 'V' && ft_cond(map->dup, i, j))
				return (1);
			if (map->dup[i][j] == 'D' && door_cond(map->dup, i, j))
				return (1);
			if (is_player(map->dup[i][j]) && player_check(map->dup, i, j))
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

void	build_check_map(t_map *map)
{
	int	i;
	int	j;
	int	f;

	map->dup = dup_map(map);
	f = 0;
	i = -1;
	j = -1;
	while (map->dup[++i])
	{
		j = -1;
		while (map->dup[i][++j])
		{
			if (str_include("NSWE", map->dup[i][j]))
			{
				f = 1;
				break ;
			}
		}
		if (f)
			break ;
	}
	flood_fill_recursive(map, i, j);
}

void	parse_map_content(t_cub *cub)
{
	if (check_texture(&cub->map))
		ft_exit("Error  -Texture", cub, 1);
	if (check_map(&cub->map))
		ft_exit("Error :InValid map\n", cub, 1);
	build_check_map(&cub->map);
	if (is_valid_map(&cub->map))
		ft_exit("Error :\n InValid map\n", cub, 1);
}
