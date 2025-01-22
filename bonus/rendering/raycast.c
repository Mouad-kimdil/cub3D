/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/12 21:07:20 by hel-asli          #+#    #+#             */
/*   Updated: 2025/01/18 17:49:40 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void raycast_calc(t_cub *cub, int ray)
{
		cub->raycast.camera_x = 2 * ray / (double)WIDTH - 1;
		cub->raycast.ray_dir.x = cub->player.dir.x + cub->player.plan.x * cub->raycast.camera_x;
		cub->raycast.ray_dir.y = cub->player.dir.y + cub->player.plan.y * cub->raycast.camera_x;
		cub->raycast.map_pos.x = (int)cub->player.pos.x;
		cub->raycast.map_pos.y = (int)cub->player.pos.y;
		cub->raycast.delta_dist.x = fabs(1 / cub->raycast.ray_dir.x);
		cub->raycast.delta_dist.y = fabs(1 / cub->raycast.ray_dir.y);
		if (cub->raycast.ray_dir.x < 0)
		{
			cub->raycast.step.x = -1;
			cub->raycast.side_dist.x = (cub->player.pos.x - cub->raycast.map_pos.x) * cub->raycast.delta_dist.x;
		}
		else
		{
			cub->raycast.step.x = 1;
			cub->raycast.side_dist.x = (cub->raycast.map_pos.x + 1.0 - cub->player.pos.x) * cub->raycast.delta_dist.x;
		}
		if (cub->raycast.ray_dir.y < 0)
		{
			cub->raycast.step.y = -1;
			cub->raycast.side_dist.y = (cub->player.pos.y - cub->raycast.map_pos.y) * cub->raycast.delta_dist.y;
		}
		else
		{
			cub->raycast.step.y = 1;
			cub->raycast.side_dist.y = (cub->raycast.map_pos.y + 1.0 - cub->player.pos.y) * cub->raycast.delta_dist.y;
		}
}

int is_door_exists(t_doors *doors, int x, int y)
{
	t_doors *tmp;

	tmp = doors;
	while (tmp)
	{
		if (tmp->pos.x == x && tmp->pos.y == y)
		{
			return (0);
		}
		tmp = tmp->next;
	}
	return (1);
}

void dda_perform(t_cub *cub, int ray)
{
	cub->raycast.hit = 0;
	// int n = 0;
	int c;
	float pr;

	c = 0;
	while (!cub->raycast.hit)
	{
		if (cub->raycast.side_dist.x < cub->raycast.side_dist.y)
		{
			cub->raycast.side_dist.x += cub->raycast.delta_dist.x;
			cub->raycast.map_pos.x += cub->raycast.step.x;
			cub->raycast.side = 0;
		}
		else
		{
			cub->raycast.side_dist.y += cub->raycast.delta_dist.y;
			cub->raycast.map_pos.y += cub->raycast.step.y;
			cub->raycast.side = 1;
		}
		if (cub->map.map[cub->raycast.map_pos.y][cub->raycast.map_pos.x] == '1')
			cub->raycast.hit = 1;
		if (cub->map.map[cub->raycast.map_pos.y][cub->raycast.map_pos.x] == 'P' && c == 0)
		{
			// dx = cub->raycast.map_pos.x;
			// dy = cub->raycast.map_pos.y;
			if (cub->raycast.side == 0)
				pr = (cub->raycast.map_pos.x - cub->player.pos.x + (1 - cub->raycast.step.x) / 2) / cub->raycast.ray_dir.x;
			else
				pr = (cub->raycast.map_pos.y - cub->player.pos.y + (1 - cub->raycast.step.y) / 2) / cub->raycast.ray_dir.y;
			// t_door_ray *n= lst_new_door(pr, cub->raycast.side);
			// n->ray_dir.x = cub->raycast.ray_dir.x; 
			// n->ray_dir.y = cub->raycast.ray_dir.y; 
			// n->ray = ray;
			// cub->door = lst_add_door(&cub->door, n);
			if (is_door_exists(cub->doors, cub->raycast.map_pos.x, cub->raycast.map_pos.y))
			{
				t_door_ray *new = lst_new_ray(pr, cub->raycast.side, ray);
				if (!new)
					ft_exit(MALLOC_FAILURE, cub, 1);
				new->ray_dir.x = cub->raycast.ray_dir.x;
				new->ray_dir.y = cub->raycast.ray_dir.y;
				t_doors *d = lst_new_door(new);
				if (!d)
					ft_exit(MALLOC_FAILURE, cub, 1);
				d->pos.x = cub->raycast.map_pos.x;
				d->pos.y = cub->raycast.map_pos.y;
				d->f = 0;
				// d->ray->prep_dist 
				d->distance = pr;
				cub->doors = lst_add_door(&cub->doors, d);
			}
			else
			{
				t_door_ray *new = lst_new_ray(pr, cub->raycast.side, ray);
				if (!new)
					ft_exit(MALLOC_FAILURE, cub, 1);
				new->ray_dir.x = cub->raycast.ray_dir.x;
				new->ray_dir.y = cub->raycast.ray_dir.y;
				t_doors *tmp = cub->doors;
				while (tmp)
				{
					if (tmp->pos.x == cub->raycast.map_pos.x && tmp->pos.y == cub->raycast.map_pos.y)
					{
						tmp->distance = pr;
						tmp->ray = lst_add_ray(&tmp->ray, new);
						break ;
					}
					tmp = tmp->next;
				}
			}
		}
	}
	if (cub->raycast.side == 0)
		cub->raycast.perp_wall_dist = (cub->raycast.map_pos.x - cub->player.pos.x + (1 - cub->raycast.step.x) / 2) / cub->raycast.ray_dir.x;
	else
		cub->raycast.perp_wall_dist = (cub->raycast.map_pos.y - cub->player.pos.y + (1 - cub->raycast.step.y) / 2) / cub->raycast.ray_dir.y;
}


void walls_text(t_cub *cub, int ray)
{
	int	y;
	if (cub->raycast.perp_wall_dist <= 0.1)
		cub->raycast.perp_wall_dist = 0.1;
	cub->raycast.line_height = (int)(HEIGHT / cub->raycast.perp_wall_dist);
	cub->raycast.draw_start = HEIGHT / 2 - cub->raycast.line_height / 2;
	if (cub->raycast.draw_start < 0)
		cub->raycast.draw_start = 0;
	cub->raycast.draw_end = cub->raycast.line_height / 2 + HEIGHT / 2;
	if (cub->raycast.draw_end >= HEIGHT)
		cub->raycast.draw_end = HEIGHT - 1;
	if (cub->raycast.side == 0)
		cub->raycast.wall_x = cub->player.pos.y + (cub->raycast.perp_wall_dist * cub->raycast.ray_dir.y);
	else
		cub->raycast.wall_x = cub->player.pos.x + (cub->raycast.perp_wall_dist * cub->raycast.ray_dir.x);
	cub->raycast.wall_x -= floor(cub->raycast.wall_x);
	cub->raycast.texture = chose_texture(cub);
	long tx = (cub->raycast.wall_x * cub->raycast.texture->width);
	if (cub->raycast.side == 0 && cub->raycast.ray_dir.x > 0)
		tx = cub->raycast.texture->width - tx - 1;
	if (cub->raycast.side == 1 && cub->raycast.ray_dir.y < 0)
		tx = cub->raycast.texture->width - tx - 1;
	double step = 1.0 * cub->raycast.texture->height / cub->raycast.line_height;
	double tex_pos = (cub->raycast.draw_start - HEIGHT / 2 + cub->raycast.line_height / 2) * step;
	y = cub->raycast.draw_start;
	while (y < cub->raycast.draw_end)
	{
		long tex_y = fmodf(tex_pos, cub->raycast.texture->height);
		if (tex_y < 0)
			tex_y += cub->raycast.texture->height;

		tex_pos += step;
		if (tx >= 0 && tx < (long)cub->raycast.texture->width && tex_y >= 0 && tex_y < (long)cub->raycast.texture->height)
		{
			uint8_t *pixel = &cub->raycast.texture->pixels[(tex_y * cub->raycast.texture->width + tx) * 4];
			uint32_t color = (pixel[0] << 24) | (pixel[1] << 16) | (pixel[2] << 8) | pixel[3];
			mlx_put_pixel(cub->img, ray, y, color);
		}
		y++;
	}
}

void door_text(t_cub *cub, t_door_ray *ray, t_doors *door)
{
	(void)door;
	int	y;

	if (ray->prep_dist <= 0.1)
		ray->prep_dist = 0.1;
	if (door->state == OPEN && ray->prep_dist <= 0.9)
		return ;
	int line_height = (int)(HEIGHT / ray->prep_dist);
	int draw_start = HEIGHT / 2 - line_height / 2;
	if (draw_start < 0)
		draw_start = 0;
	int draw_end = draw_start + (line_height * door->height);
	// if (door->state != OPENING)
	// 	draw_end -= line_height * door->height;
	if (draw_end >= HEIGHT)
		draw_end = HEIGHT - 1;
	double wx;
	if (ray->side == 0)
		wx = cub->player.pos.y + (ray->prep_dist * ray->ray_dir.y);
	else
		wx = cub->player.pos.x + (ray->prep_dist * ray->ray_dir.x);
	wx -= floor(wx);
	mlx_texture_t *t = cub->textures.door.png_texture;
	long tx = (wx * t->width);
	if (ray->side == 0 && ray->ray_dir.x > 0)
		tx = t->width - tx - 1;
	if (ray->side == 1 && ray->ray_dir.y < 0)
		tx = t->width - tx - 1;
	double step = 1.0 * t->height / line_height;
	double tex_pos = (draw_start - HEIGHT / 2 + line_height / 2) * step;
	y = draw_start;
	while (y < draw_end)
	{
		long tex_y = fmodf(tex_pos, t->height);
		if (tex_y < 0)
			tex_y += t->height;

		tex_pos += step;
		if (tx >= 0 && tx < (long)t->width && tex_y >= 0 && tex_y < (long)t->height)
		{
			uint8_t *pixel = &t->pixels[(tex_y * t->width + tx) * 4];
			uint32_t color = (pixel[0] << 24) | (pixel[1] << 16) | (pixel[2] << 8) | pixel[3];
			mlx_put_pixel(cub->img, ray->ray, y, color);
		}
		y++;
	}
}


t_doors *find_max(t_doors *doors)
{
    t_doors *tmp;
    t_doors *max = NULL;
    float max_dist = -1;

    tmp = doors;
    while (tmp)
    {
        if (!tmp->f && tmp->distance > max_dist)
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

void raycast(t_cub *cub)
{
    int ray;
    ray = 0;

    while (ray < WIDTH)
    {
        raycast_calc(cub, ray);
        dda_perform(cub, ray);
        walls_text(cub, ray);
        ceil_floor_text(cub, ray, 0);
        ceil_floor_text(cub, ray, 1);
        ray++;
    }
    t_doors *sorted = NULL;
    t_doors *current;
    
    current = cub->doors;
    while (current)
    {
        current->f = 0;
        current = current->next;
    }

    // Sort doors by distance (farthest to nearest)
    while ((current = find_max(cub->doors)) != NULL)
    {
        t_doors *new_door = lst_new_door(current->ray);
        if (!new_door)
            ft_exit(MALLOC_FAILURE, cub, 1);
            
        new_door->distance = current->distance;
        new_door->pos.x = current->pos.x;
        new_door->pos.y = current->pos.y;
		new_door->state = current->state;
		new_door->height = current->height;
        new_door->f = 0;
        sorted = lst_add_door(&sorted, new_door);
    }

    doors_clear(cub->doors);
    cub->doors = sorted;

    current = sorted;
    while (current)
    {
        t_door_ray *ray_ptr = current->ray;
        while (ray_ptr)
        {
            // if (ray_ptr->prep_dist > 0)
            // {
                door_text(cub,ray_ptr, current);
            // }
            ray_ptr = ray_ptr->next;
        }
        current = current->next;
    }
	current = cub->doors;
	while (current)
	{
		rays_clear(current->ray);
		current->ray = NULL;
		current = current->next;
	}
}
