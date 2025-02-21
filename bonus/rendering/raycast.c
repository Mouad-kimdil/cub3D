/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hamza <hamza@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/12 21:07:20 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/21 23:04:37 by hamza            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	dda_prep(t_cub *cub)
{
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
	cub->raycast.hit = 0;
}

void	raycast_calc(t_cub *cub, int ray)
{
	cub->raycast.camera_x = 2 * ray / (double)WIDTH - 1;
	cub->raycast.ray_dir.x = cub->player.dir.x + cub->player.plan.x * cub->raycast.camera_x;
	cub->raycast.ray_dir.y = cub->player.dir.y + cub->player.plan.y * cub->raycast.camera_x;
	cub->raycast.map_pos.x = (int)cub->player.pos.x;
	cub->raycast.map_pos.y = (int)cub->player.pos.y;
	cub->raycast.delta_dist.x = fabs(1 / cub->raycast.ray_dir.x);
	cub->raycast.delta_dist.y = fabs(1 / cub->raycast.ray_dir.y);
}

void	add_door_ray(t_cub *cub, int ray)
{
	float	pr;

	if (cub->raycast.side == HIT_VER)
		pr = (cub->raycast.map_pos.x - cub->player.pos.x + (1 - cub->raycast.step.x) / 2.0) / cub->raycast.ray_dir.x;
	else
		pr = (cub->raycast.map_pos.y - cub->player.pos.y + (1 - cub->raycast.step.y) / 2.0) / cub->raycast.ray_dir.y;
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
			tmp->distance = ((cub->player.pos.x - cub->raycast.map_pos.x) * (cub->player.pos.x - cub->raycast.map_pos.x)) + ((cub->player.pos.y - cub->raycast.map_pos.y) * (cub->player.pos.y - cub->raycast.map_pos.y));
			tmp->distance = sqrt(tmp->distance);
			tmp->ray = lst_add_ray(&tmp->ray, new);
			break ;
		}
		tmp = tmp->next;
	}
}

void calc_sprite(t_cub *cub)
{
	t_doors *tmp = cub->doors;
	while (tmp)
	{
		if (tmp->pos.x == cub->raycast.map_pos.x && tmp->pos.y == cub->raycast.map_pos.y)
		{
			tmp->sprite.x = cub->raycast.map_pos.x + 0.5;
			tmp->sprite.y = cub->raycast.map_pos.y + 0.5;
			tmp->distance = (cub->player.pos.x - cub->raycast.map_pos.x) * (cub->player.pos.x - cub->raycast.map_pos.x) + (cub->player.pos.y - cub->raycast.map_pos.y) * (cub->player.pos.y - cub->raycast.map_pos.y);
			tmp->distance = sqrt(tmp->distance);
			break ;
		}
		tmp = tmp->next;
	}
}

void dda_perform(t_cub *cub, int ray)
{
	while (!cub->raycast.hit)
	{
		if (cub->raycast.side_dist.x < cub->raycast.side_dist.y)
		{
			cub->raycast.side_dist.x += cub->raycast.delta_dist.x;
			cub->raycast.map_pos.x += cub->raycast.step.x;
			cub->raycast.side = HIT_VER;
		}
		else
		{
			cub->raycast.side_dist.y += cub->raycast.delta_dist.y;
			cub->raycast.map_pos.y += cub->raycast.step.y;
			cub->raycast.side = HIT_HOR;
		}
		if (cub->map.map[cub->raycast.map_pos.y][cub->raycast.map_pos.x] == '1')
			cub->raycast.hit = 1;
		if (cub->map.map[cub->raycast.map_pos.y][cub->raycast.map_pos.x] == 'P' || cub->map.map[cub->raycast.map_pos.y][cub->raycast.map_pos.x] == 'H') 
			add_door_ray(cub, ray);
		if (cub->map.map[cub->raycast.map_pos.y][cub->raycast.map_pos.x] == 'F')
		{
			calc_sprite(cub);
		}
	}
	if (cub->raycast.side == HIT_VER)
		cub->raycast.perp_wall_dist = (cub->raycast.map_pos.x - cub->player.pos.x + (1 - cub->raycast.step.x) / 2.0) / cub->raycast.ray_dir.x;
	else
		cub->raycast.perp_wall_dist = (cub->raycast.map_pos.y - cub->player.pos.y + (1 - cub->raycast.step.y) / 2.0) / cub->raycast.ray_dir.y;
}

uint32_t get_color_fog(uint8_t *pixel, float distance)
{
	unsigned char red;
	unsigned char green;
	unsigned char blue;
	unsigned char alpha;

	if (distance < 1.0)
		distance = 1.0;
	if (pixel[0] == 0 && pixel[1] == 0 && pixel[2] == 0 && pixel[3] == 255)
	{
		red = pixel[0];
		green = pixel[1];
		blue = pixel[2];
		alpha = pixel[3];
	}
	else
	{
		red = pixel[0] / distance;
		green = pixel[1] / distance;
		blue = pixel[2] / distance;
		alpha = pixel[3];
	}
	uint32_t color = (red << 24) | (green << 16) | (blue << 8) | alpha;
	return (color);
}

void	pre_wall_tex(t_cub *cub)
{
	cub->raycast.line_height = (int)(HEIGHT / cub->raycast.perp_wall_dist);
	cub->raycast.draw_start = HEIGHT / 2 - cub->raycast.line_height / 2;
	if (cub->raycast.draw_start < 0)
		cub->raycast.draw_start = 0;
	cub->raycast.draw_end = cub->raycast.draw_start + cub->raycast.line_height;
	if (cub->raycast.draw_end >= HEIGHT)
		cub->raycast.draw_end = HEIGHT - 1;
	if (cub->raycast.side == HIT_VER)
		cub->raycast.wall_x = cub->player.pos.y + (cub->raycast.perp_wall_dist * cub->raycast.ray_dir.y);
	else
		cub->raycast.wall_x = cub->player.pos.x + (cub->raycast.perp_wall_dist * cub->raycast.ray_dir.x);
	cub->raycast.wall_x -= floor(cub->raycast.wall_x);
	cub->raycast.texture = chose_texture(cub);
	cub->raycast.tx = (cub->raycast.wall_x * cub->raycast.texture->width);
	if (cub->raycast.side == HIT_VER && cub->raycast.ray_dir.x > 0)
		cub->raycast.tx = cub->raycast.texture->width - cub->raycast.tx - 1;
	if (cub->raycast.side == HIT_HOR && cub->raycast.ray_dir.y < 0)
		cub->raycast.tx = cub->raycast.texture->width - cub->raycast.tx - 1;
	cub->raycast.offset = 1.0 * cub->raycast.texture->height / cub->raycast.line_height;
	cub->raycast.tex_pos = (cub->raycast.draw_start - HEIGHT / 2.0 + cub->raycast.line_height / 2.0) * cub->raycast.offset;
}

void	walls_tex(t_cub *cub, int ray)
{
	int			y;
	long		tex_y;
	uint8_t		*pixel;
	uint32_t	color;

	y = cub->raycast.draw_start;
	while (y < cub->raycast.draw_end)
	{
		tex_y = fmodf(cub->raycast.tex_pos, cub->raycast.texture->height);
		if (tex_y < 0)
			tex_y += cub->raycast.texture->height;
		cub->raycast.tex_pos += cub->raycast.offset;
		if (cub->raycast.tx >= 0 && cub->raycast.tx < (long)cub->raycast.texture->width && tex_y >= 0 && tex_y < (long)cub->raycast.texture->height)
		{
			pixel = &cub->raycast.texture->pixels[(tex_y * cub->raycast.texture->width + cub->raycast.tx) * 4];
			color = get_color_fog(pixel, cub->raycast.perp_wall_dist);
			mlx_put_pixel(cub->img, ray, y, color);
		}
		y++;
	}
}

void door_text(t_cub *cub, t_door_ray *ray, t_doors *door)
{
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
	if (draw_end >= HEIGHT)
		draw_end = HEIGHT - 1;
	double wx;
	if (ray->side == 0)
		wx = cub->player.pos.y + (ray->prep_dist * ray->ray_dir.y);
	else
		wx = cub->player.pos.x + (ray->prep_dist * ray->ray_dir.x);
	wx -= floor(wx);
	mlx_texture_t *t = door->door;
	long tx = (wx * t->width);
	if (ray->side == 0 && ray->ray_dir.x > 0)
		tx = t->width - tx - 1;
	if (ray->side == 1 && ray->ray_dir.y < 0)
		tx = t->width - tx - 1;
	double step = 1.0 * t->height / line_height;
	double tex_pos = (draw_start - (HEIGHT / 2.0 -line_height / 2.0)) * step;
	if (door->state == OPENING || door->state == CLOSING)
		tex_pos = (draw_start - draw_end) * step;
	y = draw_start;
	while (y < draw_end)
	{
		long tex_y = (long)tex_pos % t->height;
		if (tex_y < 0)
			tex_y += t->height;
		tex_pos += step;
		if (tx >= 0 && tx < (long)t->width && tex_y >= 0 && tex_y < (long)t->height)
		{
			uint8_t *pixel = &t->pixels[(tex_y * t->width + tx) * 4];
			uint32_t color = get_color_fog(pixel, ray->prep_dist);
			if (color != 255)
				mlx_put_pixel(cub->img, ray->ray, y, color);
		}
		y++;
	}
}

void door_t(t_cub *cub, t_door_ray *ray, t_doors *door)
{
	int	y;

	int line_height = (int)(HEIGHT / ray->prep_dist);
	int draw_start = HEIGHT / 2 - line_height / 2;;
	if (draw_start < 0)
		draw_start = 0;
	int draw_end = line_height / 2 + HEIGHT / 2;
	if (draw_end >= HEIGHT)
		draw_end = HEIGHT - 1;
	double wx;
	if (ray->side == 0)
		wx = cub->player.pos.y + (ray->prep_dist * ray->ray_dir.y);
	else
		wx = cub->player.pos.x + (ray->prep_dist * ray->ray_dir.x);
	wx -= floor(wx);
	mlx_texture_t *t = door->door;
	long tx = (wx * t->width);
	if (ray->side == 0 && ray->ray_dir.x > 0)
		tx = t->width - tx - 1;
	if (ray->side == 1 && ray->ray_dir.y < 0)
		tx = t->width - tx - 1;
	double step = 1.0 * t->height / line_height;
	double tex_pos = (draw_start - HEIGHT / 2.0 + line_height / 2.0) * step;
	y = draw_start;
	while (y < draw_end)
	{
		long tex_y = (long)tex_pos % t->height;
		if (tex_y < 0)
			tex_y += t->height;

		tex_pos += step;
		if (tx >= 0 && tx < (long)t->width && tex_y >= 0 && tex_y < (long)t->height)
		{
			uint8_t *pixel = &t->pixels[(tex_y * t->width + tx) * 4];
			uint32_t color = get_color_fog(pixel, door->distance);
			if (color != 255)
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

void swap_content(t_doors *tmp, t_doors *max)
{
    // Swap all fields between tmp and max
    t_doors temp;

    temp.distance = tmp->distance;
    temp.f = tmp->f;
    temp.door = tmp->door;
    temp.pos = tmp->pos;
    temp.prev_pr = tmp->prev_pr;
    temp.state = tmp->state;
    temp.ray = tmp->ray;  // Swap the ray pointer
    temp.type = tmp->type;
    temp.height = tmp->height;
	temp.sprite = tmp->sprite;

    tmp->distance = max->distance;
    tmp->f = max->f;
    tmp->door = max->door;
    tmp->pos = max->pos;
    tmp->prev_pr = max->prev_pr;
    tmp->state = max->state;
    tmp->ray = max->ray;  // Swap the ray pointer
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
	if (!doors || !doors->next)
		return ;
	t_doors *tmp;
	t_doors *max;
	t_doors *cur;

	tmp = doors;
	while (tmp) {
		max = NULL;
		cur = tmp->next;
		while (cur)
		{
			if (cur->distance >= tmp->distance)
			{
				max = cur;
			}
			cur = cur->next;
		}
		if (max && tmp != max)
			swap_content(tmp, max);
		tmp = tmp->next;
	}
}
int in_fov(t_doors *doors)
{
	int i = 0;
	t_doors *tmp;

	tmp = doors;
	while (tmp)
	{
		if (tmp->distance >= 0)
			i++;
		tmp = tmp->next;
	}

	return (i);
}

void raycast(t_cub *cub)
{
    int			ray;
    t_doors		*current;
	t_door_ray	*t;

    ray = 0;

    while (ray < WIDTH)
    {
        raycast_calc(cub, ray);
		dda_prep(cub);
        dda_perform(cub, ray);
        ceil_floor_text(cub, ray, 1);
		pre_wall_tex(cub);
        walls_tex(cub, ray);
        ceil_floor_text(cub, ray, 0);
		cub->raycast.zbuffer[ray] = cub->raycast.perp_wall_dist;
        ray++;
    }
	
	// render doors & sprites if in Fov at least one 


	if (in_fov(cub->doors))
	{
		sort_doors(cub->doors);
		current = cub->doors;
		// fprintf(stderr, "-------------------------\n");
		while (current)
		{
			if (current->distance > 0)
			{
				// fprintf(stderr, "%s -- %f\n", current->type == SPRITE ? "sprite" : "door", current->distance);
				if (current->type != SPRITE)
				{
					t = current->ray;
					while (t)
					{
						if (current->type == SLIDE_UP)
							door_text(cub, t, current);
						else if (current->type == HIDDEN)
							door_t(cub, t, current);
						t = t->next;
					}
				}
				else if (current->type == SPRITE)
					render_sprites(cub, &current->sprite);
			}
			current = current->next;
		}
		// fprintf(stderr, "-------------------------\n");
	}
}
