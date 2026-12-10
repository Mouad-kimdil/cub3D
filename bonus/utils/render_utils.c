/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 01:18:41 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/23 23:35:54 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

double	dist_to(t_cub *cub, t_vector p)
{
	return (hypot(p.x - cub->player.pos.x, p.y - cub->player.pos.y));
}

static void	add_draw(t_cub *cub, int kind, void *ptr, double dist)
{
	cub->draw[cub->ndraw].kind = kind;
	cub->draw[cub->ndraw].ptr = ptr;
	cub->draw[cub->ndraw].dist = dist;
	cub->ndraw++;
}

void	build_draw_list(t_cub *cub)
{
	t_doors	*d;
	int		i;

	cub->ndraw = 0;
	d = cub->doors;
	while (d)
	{
		if (d->type == SPRITE && d->sprite.state != DEAD)
			add_draw(cub, DRAW_ENEMY, d, dist_to(cub, d->sprite.pos));
		else if (d->type != SPRITE && d->distance >= 0)
			add_draw(cub, DRAW_DOOR, d, d->distance);
		d = d->next;
	}
	i = 0;
	while (i < cub->total_enemies)
	{
		if (cub->pickups[i].active)
			add_draw(cub, DRAW_PICKUP, &cub->pickups[i],
				dist_to(cub, cub->pickups[i].pos));
		i++;
	}
}

void	sort_draw_list(t_draw *arr, int n)
{
	int		i;
	int		j;
	t_draw	key;

	i = 1;
	while (i < n)
	{
		key = arr[i];
		j = i - 1;
		while (j >= 0 && arr[j].dist < key.dist)
		{
			arr[j + 1] = arr[j];
			j--;
		}
		arr[j + 1] = key;
		i++;
	}
}
