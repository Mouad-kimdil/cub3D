/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_entities.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 19:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

static void	mini_dot(t_cub *cub, t_vector pos, int r, uint32_t color)
{
	t_vect_int	c;
	t_vect_int	p;
	int			x;
	int			y;

	c.x = (int)(cub->minimap.center.x + (pos.x - cub->player.pos.x)
			* cub->minimap.tile_size);
	c.y = (int)(cub->minimap.center.y + (pos.y - cub->player.pos.y)
			* cub->minimap.tile_size);
	y = -r;
	while (y <= r)
	{
		x = -r;
		while (x <= r)
		{
			p.x = c.x + x;
			p.y = c.y + y;
			if (x * x + y * y <= r * r)
				draw_tile_helper(cub, p, color);
			x++;
		}
		y++;
	}
}

void	draw_minimap_entities(t_cub *cub)
{
	t_doors	*d;
	int		i;

	d = cub->doors;
	while (d)
	{
		if (d->type == SPRITE && d->sprite.state == ALIVE && d->sprite.visible)
			mini_dot(cub, d->sprite.pos, 2, 0xE53935FF);
		d = d->next;
	}
	i = 0;
	while (i < cub->total_enemies)
	{
		if (cub->pickups[i].active && cub->pickups[i].type == PICK_HEALTH)
			mini_dot(cub, cub->pickups[i].pos, 1, 0x4CAF50FF);
		else if (cub->pickups[i].active)
			mini_dot(cub, cub->pickups[i].pos, 1, 0xFFC107FF);
		i++;
	}
}
