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

void	slide_door(t_doors *door, double step)
{
	if (door->state == OPENING)
	{
		door->height -= step;
		if (door->height <= DOOR_OPEN_HEIGHT)
		{
			door->height = DOOR_OPEN_HEIGHT;
			door->state = OPEN;
		}
	}
	else if (door->state == CLOSING)
	{
		door->height += step;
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
		if (!door->found)
		{
			door->found = 1;
			cub->secrets++;
			show_msg(cub, "SECRET FOUND");
			sound_play(cub, SND_SECRET, 0.9f);
		}
	}
	else if (door->state == CLOSING)
	{
		door->door = cub->close_hidden_png;
		door->state = CLOSE;
	}
}

void	door_animation(t_doors *door, t_cub *cub)
{
	if (door->type == SLIDE_UP)
		slide_door(door, DOOR_SPEED * cub->dt);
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
	t_doors	*min;

	min = NULL;
	while (doors)
	{
		if (doors->type != SPRITE && doors->distance >= 0
			&& (!min || doors->distance < min->distance))
			min = doors;
		doors = doors->next;
	}
	return (min);
}
