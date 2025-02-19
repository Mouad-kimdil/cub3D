/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_lst.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hamza <hamza@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 16:43:43 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/19 10:53:35 by hamza            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "../../includes/cub3D_bonus.h"

size_t lst_size(t_doors *door)
{
   size_t i = 0;

    t_doors *tmp;
    if (!door)
        return (0);
    tmp = door;
   while (tmp)
   {
    i++;
    tmp = tmp->next;
   } 
   return (i);
}

t_doors *lst_new_door(t_door_ray *ray, int x, int y, t_door_type type)
{
    t_doors *new;

    new = malloc(sizeof(t_doors));
    if (!new)
        return (NULL);
    new->distance = -1;
    new->f = 0;
    new->ray =  ray;
	new->pos.x = x;
	new->pos.y = y;
    new->state = CLOSE;
    new->type = type;
    new->height = 1.0;
    new->next = NULL;
    return (new);
}

t_doors *get_last_door(t_doors *doors)
{
    t_doors *tmp;
	t_doors *target;

    tmp = doors;
	target = NULL;
    while (tmp && tmp->next)
    {
        if (tmp->next->distance < 0)
            break;
		if (tmp->state == OPENING || tmp->state == CLOSING)
			return (tmp);
        tmp = tmp->next;
		target = tmp;
    }
    return (target);
}

t_door_ray *lst_new_ray(float pre, int side, int ray)
{
    t_door_ray *new = malloc(sizeof(t_door_ray));
    if (!new)
        return (NULL);
    new->prep_dist = pre;
    new->side = side;
    new->ray = ray;
    new->next = NULL;
    return (new);
}

t_door_ray *lst_add_ray(t_door_ray **rays, t_door_ray *ray)
{

    t_door_ray *tmp;

    if (!rays || !ray)
        return (NULL);
    if (!*rays)
    {
        *rays = ray;
        return (*rays);
    }
    tmp = *rays;
    while (tmp->next)
    {
        tmp = tmp->next;
    } 
    tmp->next = ray;
    return (*rays);
}

t_doors *lst_add_door(t_doors **door, t_doors *new)
{
    t_doors *tmp;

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

void doors_clear(t_doors *doors)
{
    t_doors *tmp;
    t_doors *curr;

    curr = doors;
    while (curr)
    {
        tmp = curr;
        curr = curr->next;
        ft_free((void **)&tmp);
    }
}

void rays_clear(t_doors *doors)
{
	t_doors *tmp;

	tmp = doors;
    while (tmp)
    {
		t_door_ray *t = tmp->ray;
		t_door_ray *c;
		while (t)
		{
			c = t;
			t = t->next;
			ft_free((void **)&c);
		}
		// if (tmp->state == OPEN || tmp->state == CLOSE)
		// 	tmp->s = 0;
		tmp->ray = NULL;
		tmp->distance = -1;
		tmp->sprite.distance = -1;
		tmp->f = 0;
		tmp = tmp->next;
    }
}