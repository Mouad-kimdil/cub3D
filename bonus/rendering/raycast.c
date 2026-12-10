/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/24 00:46:29 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/24 00:50:26 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	door_info(t_cub *cub, t_doors *target, int ray)
{
	t_door_ray	*r;

	if (target->nrays >= WIDTH)
		return ;
	r = &target->rays[target->nrays];
	target->nrays++;
	r->prep_dist = calculate_distance(cub);
	r->side = cub->raycast.side;
	r->ray = ray;
	r->ray_dir = cub->raycast.ray_dir;
	target->distance = hypot(cub->player.pos.x - (target->pos.x + 0.5),
			cub->player.pos.y - (target->pos.y + 0.5));
}

void	add_door_ray(t_cub *cub, int ray)
{
	t_doors	*door;

	door = find_door(cub->doors, cub->raycast.map_pos.x,
			cub->raycast.map_pos.y);
	if (door)
		door_info(cub, door, ray);
}

static void	render_item(t_cub *cub, t_draw *item)
{
	t_bill	b;

	if (item->kind == DRAW_DOOR)
	{
		render_door(cub, (t_doors *)item->ptr);
		return ;
	}
	if (item->kind == DRAW_ENEMY)
		enemy_bill(&((t_doors *)item->ptr)->sprite, &b);
	else
		pickup_bill(cub, (t_pickup *)item->ptr, &b);
	render_bill(cub, &b);
}

void	render_assets(t_cub *cub)
{
	int	i;

	build_draw_list(cub);
	sort_draw_list(cub->draw, cub->ndraw);
	i = 0;
	while (i < cub->ndraw)
	{
		render_item(cub, &cub->draw[i]);
		i++;
	}
}

void	raycast(t_cub *cub)
{
	int	ray;

	ray = 0;
	while (ray < WIDTH)
	{
		raycast_calc(cub, ray);
		dda_prep(cub);
		dda_perform(cub, ray);
		pre_wall_tex(cub);
		walls_tex(cub, ray);
		ceil_texture(cub, ray, 0);
		floor_texture(cub, ray, cub->raycast.draw_end);
		cub->raycast.zbuffer[ray] = cub->raycast.perp_wall_dist;
		ray++;
	}
	render_assets(cub);
}
