/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_lst.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hamza <hamza@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 16:43:43 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/22 17:14:36 by hamza            ###   ########.fr       */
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
	t_doors	*curr;

	curr = doors;
	while (curr)
	{
		tmp = curr;
		curr = curr->next;
		ft_free((void **)&tmp);
	}
}

void	rays_clear(t_doors *doors)
{
	t_doors		*tmp;
	t_door_ray	*t;
	t_door_ray	*c;

	tmp = doors;
	while (tmp)
	{
		t = tmp->ray;
		while (t)
		{
			c = t;
			t = t->next;
			ft_free((void **)&c);
		}
        // if (tmp->state == OPEN || tmp->state == CLOSE)
        //     tmp->s = 0;
        tmp->ray = NULL;
		tmp->distance = -1;
		tmp->sprite.distance = -1;
		tmp->f = 0;
		tmp = tmp->next;
	}
}
