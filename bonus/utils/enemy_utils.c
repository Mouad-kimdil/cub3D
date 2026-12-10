/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 15:30:10 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/23 23:55:30 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

t_doors	*find_door(t_doors *doors, int x, int y)
{
	while (doors)
	{
		if (doors->type != SPRITE && doors->pos.x == x && doors->pos.y == y)
			return (doors);
		doors = doors->next;
	}
	return (NULL);
}

char	map_cell(t_cub *cub, int x, int y)
{
	if (y < 0 || y >= cub->rows || x < 0 || x >= cub->row_len[y])
		return (' ');
	return (cub->map.map[y][x]);
}

int	cell_walkable(t_cub *cub, int x, int y)
{
	char	c;
	t_doors	*door;

	c = map_cell(cub, x, y);
	if (c == '0')
		return (1);
	if (c != 'P' && c != 'H')
		return (0);
	door = find_door(cub->doors, x, y);
	return (door && (door->state == OPEN || door->state == OPENING));
}

int	bullet_blocked(t_cub *cub, int x, int y)
{
	char	c;
	t_doors	*door;

	c = map_cell(cub, x, y);
	if (c == '0')
		return (0);
	if (c != 'P' && c != 'H')
		return (1);
	door = find_door(cub->doors, x, y);
	return (!door || door->state != OPEN);
}
