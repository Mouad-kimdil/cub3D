/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_lst.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 16:43:43 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/24 00:35:40 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

t_doors	*lst_add_door(t_doors **door, t_doors *new)
{
	t_doors	*tmp;

	if (!door || !new)
		return (NULL);
	if (!*door)
	{
		*door = new;
		return (*door);
	}
	tmp = *door;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
	return (*door);
}

void	doors_clear(t_doors *doors)
{
	t_doors	*tmp;

	while (doors)
	{
		tmp = doors;
		doors = doors->next;
		free(tmp->rays);
		free(tmp);
	}
}

void	rays_clear(t_doors *doors)
{
	while (doors)
	{
		doors->nrays = 0;
		doors->distance = -1;
		doors = doors->next;
	}
}
