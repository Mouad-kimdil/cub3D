/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_anim.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 15:27:41 by hel-asli          #+#    #+#             */
/*   Updated: 2025/03/02 00:59:56 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	slide_door(t_doors *door, float speed)
{
	if (door->state == OPENING)
	{
		door->height -= 0.05 * speed;
		if (door->height <= 0.00)
		{
			door->height = 0.00;
			door->state = OPEN;
		}
	}
	else if (door->state == CLOSING)
	{
		door->height += 0.05 * speed;
		if (door->height >= 1.0)
		{
			door->height = 1.0;
			door->state = CLOSE;
		}
	}
}

void	hidden_door(t_doors *door, t_cub *cub)
{
	if (door->state == OPENING)
	{
		door->door = cub->open_hidden_png;
		door->state = OPEN;
	}
	else if (door->state == CLOSING)
	{
		door->door = cub->close_hidden_png;
		door->state = CLOSE;
	}
}

void	door_animation(t_doors *door, t_cub *cub)
{
	float	speed;

	speed = 1.0;
	if (door->type == SLIDE_UP)
		slide_door(door, speed);
	else
		hidden_door(door, cub);
}

void	update_door(t_cub *cub)
{
	t_doors	*tmp;

	tmp = cub->doors;
	while (tmp)
	{
		if ((tmp->type == SLIDE_UP || tmp->type == HIDDEN)
			&& (tmp->state == OPENING || tmp->state == CLOSING))
			door_animation(tmp, cub);
		tmp = tmp->next;
	}
}

t_doors	*target_door(t_doors *doors)
{
	t_doors	*tmp;
	t_doors	*min;

	min = doors;
	if (!doors)
		return (NULL);
	if (!min->next)
		return (min);
	tmp = min->next;
	while (tmp)
	{
		if (tmp->type == SPRITE || tmp->distance == -1)
		{
			tmp = tmp->next;
			continue ;
		}
		if (tmp->distance < min->distance)
			min = tmp;
		tmp = tmp->next;
	}
	return (min);
}
