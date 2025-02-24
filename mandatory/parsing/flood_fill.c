/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/24 20:19:47 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/24 20:29:49 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D.h"

int	is_valid_helper(t_map *map)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (map->dup[i])
	{
		j = 0;
		while (map->dup[i][j])
		{
			if (map->dup[i][j] == 'V' && ft_cond(map->dup, i, j))
				return (1);
			if (is_player(map->dup[i][j]) && player_check(map->dup, i, j))
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

int	in_bounds(t_map *map, int x, int y)
{
	return (x >= 0 && y >= 0 && x < arr_len(map->dup)
		&& y < ft_strlen(map->dup[x]));
}

void	flood_fill_recursive(t_map *map, int x, int y)
{
	if (!in_bounds(map, x, y))
		return ;
	if (map->dup[x][y] == '1' || map->dup[x][y] == 'V' || map->dup[x][y] == 'B')
		return ;
	if (map->dup[x][y] == '0')
		map->dup[x][y] = 'V';
	if (map->dup[x][y] == 32 || map->dup[x][y] == '\t')
		map->dup[x][y] = 'B';
	flood_fill_recursive(map, x - 1, y);
	flood_fill_recursive(map, x + 1, y);
	flood_fill_recursive(map, x, y - 1);
	flood_fill_recursive(map, x, y + 1);
}

void	build_check_map(t_map *map)
{
	int	i;
	int	j;
	int	f;

	i = 0;
	j = 0;
	f = 0;
	map->dup = dup_map(map);
	while (map->dup[i])
	{
		j = 0;
		while (map->dup[i][j])
		{
			if (str_include("NSWE", map->dup[i][j]))
			{
				f = 1;
				break ;
			}
			j++;
		}
		if (f)
			break ;
		i++;
	}
	flood_fill_recursive(map, i, j);
}

void	parse_map_content(t_cub *cub)
{
	if (check_texture(cub))
		ft_exit("Error  -Texture", cub, 1);
	if (!check_colors(&cub->map.ceil) || !check_colors(&cub->map.floor))
		ft_exit("Error Color", cub, 1);
	if (check_map(&cub->map))
		ft_exit("Error :InValid map\n", cub, 1);
	build_check_map(&cub->map);
	if (is_valid_map(&cub->map))
		ft_exit("Error :\n InValid map\n", cub, 1);
}
