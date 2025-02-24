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
	t_door_ray	*new;
	float		pr;

	pr = calculate_distance(cub);
	new = lst_new_ray(pr, cub->raycast.side, ray);
	if (!new)
		ft_exit(MALLOC_FAILURE, cub, 1);
	new->ray_dir.x = cub->raycast.ray_dir.x;
	new->ray_dir.y = cub->raycast.ray_dir.y;
	target->distance = ((cub->player.pos.x - cub->raycast.map_pos.x)
			* (cub->player.pos.x - cub->raycast.map_pos.x))
		+ ((cub->player.pos.y - cub->raycast.map_pos.y)
			* (cub->player.pos.y - cub->raycast.map_pos.y));
	target->distance = sqrt(target->distance);
	target->ray = lst_add_ray(&target->ray, new);
}

void	add_door_ray(t_cub *cub, int ray)
{
	t_doors		*tmp;

	tmp = cub->doors;
	while (tmp)
	{
		if (tmp->pos.x == cub->raycast.map_pos.x
			&& tmp->pos.y == cub->raycast.map_pos.y)
		{
			door_info(cub, tmp, ray);
			break ;
		}
		tmp = tmp->next;
	}
}

void	render_door(t_cub *cub, t_doors *door)
{
	t_door_ray	*t;

	t = door->ray;
	while (t)
	{
		if (door->type == SLIDE_UP)
			door_text(cub, t, door);
		else if (door->type == HIDDEN)
			door_t(cub, t, door);
		t = t->next;
	}
}

void	render_assets(t_cub *cub)
{
	t_doors		*current;

	if (in_fov(cub->doors))
	{
		sort_doors(cub->doors);
		current = cub->doors;
		while (current)
		{
			if (current->distance > 0)
			{
				if (current->type == SPRITE)
					render_sprites(cub, &current->sprite);
				else
					render_door(cub, current);
			}
			current = current->next;
		}
	}
}

void	raycast(t_cub *cub)
{
	int			ray;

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
