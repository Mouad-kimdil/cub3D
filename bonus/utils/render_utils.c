/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 01:18:41 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/23 02:34:32 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

t_doors	*find_max(t_doors *doors)
{
	t_doors	*tmp;
	t_doors	*max;
	float	max_dist;

	tmp = doors;
	max = NULL;
	max_dist = -1;
	while (tmp)
	{
		if (!tmp->f && tmp->distance >= max_dist)
		{
			max_dist = tmp->distance;
			max = tmp;
		}
		tmp = tmp->next;
	}
	if (max)
		max->f = 1;
	return (max);
}

void swap_helper(t_doors *temp, t_doors *tmp)
{
	temp->distance = tmp->distance;
	temp->f = tmp->f;
	temp->door = tmp->door;
	temp->pos = tmp->pos;
	temp->prev_pr = tmp->prev_pr;
	temp->state = tmp->state;
	temp->ray = tmp->ray;
	temp->type = tmp->type;
	temp->height = tmp->height;
	temp->sprite = tmp->sprite;

}

void	swap_content(t_doors *tmp, t_doors *max)
{
	t_doors	temp;

	swap_helper(&temp, tmp);
	tmp->distance = max->distance;
	tmp->f = max->f;
	tmp->door = max->door;
	tmp->pos = max->pos;
	tmp->prev_pr = max->prev_pr;
	tmp->state = max->state;
	tmp->ray = max->ray;
	tmp->type = max->type;
	tmp->height = max->height;
	tmp->sprite = max->sprite;
	max->distance = temp.distance;
	max->f = temp.f;
	max->door = temp.door;
	max->pos = temp.pos;
	max->prev_pr = temp.prev_pr;
	max->state = temp.state;
	max->ray = temp.ray;
	max->type = temp.type;
	max->height = temp.height;
	max->sprite = temp.sprite;
}

void sort_doors(t_doors *doors)
{
	t_doors	*tmp;
	t_doors	*max;
	t_doors	*cur;

	if (!doors || !doors->next)
		return ;
	tmp = doors;
	while (tmp)
	{
		max = tmp;
		cur = tmp->next;
		while (cur)
		{
			if (cur->distance > max->distance)
			{
				max = cur;
			}
			cur = cur->next;
		}
		if (max != tmp)
			swap_content(tmp, max);
		tmp = tmp->next;
	}
}

int	in_fov(t_doors *doors)
{
	int		i;
	t_doors	*tmp;

	tmp = doors;
	i = 0;
	while (tmp)
	{
		if (tmp->distance >= 0)
			i++;
		tmp = tmp->next;
	}
	return (i);
}
