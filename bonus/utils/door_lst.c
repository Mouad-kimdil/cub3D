/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_lst.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 16:43:43 by hel-asli          #+#    #+#             */
/*   Updated: 2025/01/17 16:43:45 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "../../includes/cub3D_bonus.h"

size_t lst_size(t_door *door)
{
   size_t i = 0;

    t_door *tmp;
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

t_door *lst_new_door(float prep, int side)
{
    t_door *new;

    new = malloc(sizeof(t_door));
    if (!new)
        return (NULL);
    new->prep_dist = prep;
    new->side = side;
    new->next = NULL;
    return (new);
}

t_door *lst_add_door(t_door **door, t_door *new)
{
    t_door *tmp;

    if (!door || !new)
        return (NULL);
    if (!*door)
    {
        *door = new;
        return (*door);
    }
    tmp = *door;
    while (tmp->next)
    {
        tmp = tmp->next;
    } 
    tmp->next = new;
    return (*door);
}


void doors_clear(t_door *doors)
{
    t_door *tmp;
    t_door *curr;

    curr = doors;
    while (curr)
    {
        tmp = curr;
        curr = curr->next;
        free(tmp);
    }
}

