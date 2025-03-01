/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:24:59 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:25:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

int	only_map_chars(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (!str_include("10NSWEPHF \t\n", str[i]))
			return (1);
		i++;
	}
	return (0);
}

int	set_grid(t_map *map)
{
	map->map = add_arr(map->map, map->line);
	free_line(&map->line);
	while (true)
	{
		map->line = get_next_line(map->fd);
		if (!map->line)
			break ;
		if (empty_line(map->line))
			return (free_line(&map->line), 0);
		map->map = add_arr(map->map, map->line);
		if (only_map_chars(map->line))
			return (free_line(&map->line), 1);
		free_line(&map->line);
	}
	return (0);
}

int	check_rest(t_map *map)
{
	while (true)
	{
		map->line = get_next_line(map->fd);
		if (!map->line)
			break ;
		if (!empty_line(map->line))
			return (free_line(&map->line), 1);
		free_line(&map->line);
	}
	return (0);
}

void	comp_read(t_cub *cub, t_map *map)
{
	if (set_grid(map))
		ft_exit(INV_CHAR, cub, 1);
	if (check_rest(map))
		ft_exit(INV_CON, cub, 1);
}

void	read_map(t_cub *cub)
{
	int	i;

	i = 0;
	while (true)
	{
		cub->map.line = get_next_line(cub->map.fd);
		if (!cub->map.line)
			ft_exit(INVALID_MAP, cub, 1);
		else if (empty_line(cub->map.line))
		{
			free_line(&cub->map.line);
			continue ;
		}
		else if (only_one(cub->map.line))
			break ;
		if (check_line(cub, &cub->map, cub->map.line))
			exit_invalid_config(cub);
		free_line(&cub->map.line);
		i++;
	}
	if (i != 6)
		exit_invalid_config(cub);
	comp_read(cub, &cub->map);
}
