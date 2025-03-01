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
	t_doors	*tmp;

	if (!door)
		return (0);
	tmp = door;
	i = 0;
	while (tmp)
	{
		tmp = tmp->next;
		i++;
	}
	return (i);
}

t_doors	*lst_new_door(t_door_ray *ray, int x, int y, t_door_type type)
{
	t_doors	*new;

	new = malloc(sizeof(t_doors));
	if (!new)
		return (NULL);
	new->distance = -1;
	new->f = 0;
	new->ray = ray;
	new->pos.x = x;
	new->pos.y = y;
	new->state = CLOSE;
	new->type = type;
	new->height = 1.0;
	new->next = NULL;
	return (new);
}

t_doors	*get_last_door(t_doors *doors)
{
	t_doors	*tmp;

	tmp = doors;
	while (tmp && tmp->next)
	{
		if (tmp->next->distance < 0)
			break ;
		tmp = tmp->next;
	}
	return (tmp);
}

t_door_ray	*lst_new_ray(float pre, int side, int ray)
{
	t_door_ray	*new;

	new = malloc(sizeof(t_door_ray));
	if (!new)
		return (NULL);
	new->prep_dist = pre;
	new->side = side;
	new->ray = ray;
	new->next = NULL;
	return (new);
}

t_door_ray	*lst_add_ray(t_door_ray **rays, t_door_ray *ray)
{
	t_door_ray	*tmp;

	if (!rays || !ray)
		return (NULL);
	if (!*rays)
	{
		*rays = ray;
		return (*rays);
	}
	tmp = *rays;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = ray;
	return (*rays);
}
