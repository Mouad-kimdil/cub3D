/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:13:16 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:23:12 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

size_t	lst_size(t_doors *door)
{
	size_t	i;

	i = 0;
	while (door)
	{
		door = door->next;
		i++;
	}
	return (i);
}

t_doors	*lst_new_door(int x, int y, t_door_type type)
{
	t_doors	*new;

	new = malloc(sizeof(t_doors));
	if (!new)
		return (NULL);
	ft_memset(new, 0, sizeof(t_doors));
	new->distance = -1;
	new->pos.x = x;
	new->pos.y = y;
	new->state = CLOSE;
	new->type = type;
	new->height = 1.0;
	if (type != SPRITE)
	{
		new->rays = malloc(sizeof(t_door_ray) * WIDTH);
		if (!new->rays)
		{
			free(new);
			return (NULL);
		}
	}
	return (new);
}
