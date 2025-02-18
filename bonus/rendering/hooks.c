/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/12 21:09:35 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/16 17:05:37 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"
#include "math.h"

void	rotate(t_cub *cub, double rot_speed)
{
	double	old_dir_x;
	double	old_plane_x;

    old_dir_x = cub->player.dir.x;	
	cub->player.dir.x = cub->player.dir.x * cos(rot_speed) - cub->player.dir.y * sin(rot_speed);
	cub->player.dir.y = old_dir_x * sin(rot_speed) + cub->player.dir.y * cos(rot_speed);
	old_plane_x = cub->player.plan.x;
	cub->player.plan.x = cub->player.plan.x * cos(rot_speed) - cub->player.plan.y * sin(rot_speed);
	cub->player.plan.y = old_plane_x * sin(rot_speed) + cub->player.plan.y * cos(rot_speed);
}

bool	check_mouse(int check, int mouse_x, int mouse_y)
{
	return ((mouse_x < 0 || mouse_x > WIDTH || mouse_y < 0 || mouse_y > HEIGHT) && check == 0);
}

void	handle_mouse(t_cub *cub)
{
	static int	old_mouse_x;
	int			mouse_x;
	int			mouse_y;
	int			delta_x;

	mlx_get_mouse_pos(cub->mlx, &mouse_x, &mouse_y);
	if (!check_mouse(cub->check, mouse_x, mouse_y))
	{
		delta_x = mouse_x - old_mouse_x;
		if (delta_x > 0)
			rotate(cub, cub->player.rot_speed + 0.1);
		else if (delta_x < 0)
			rotate(cub, -cub->player.rot_speed - 0.1);
		old_mouse_x = mouse_x;
	}
}

int is_valid_move(t_cub *cub , int x, int y)
{
	if (cub->map.map[y][x] == '0')
		return (1);
	if (cub->map.map[y][x] == 'P' || cub->map.map[y][x] == 'H')
	{
		for (t_doors *tmp = cub->doors; tmp; tmp = tmp->next)
		{
			if (tmp->pos.x == x && tmp->pos.y == y && tmp->state != CLOSE)
			{
				return (1);
			}
		}
	}
	return (0);
}

void	move_player_up_down(t_cub *cub, int dir)
{
	if (dir == -1)
	{
		if (is_valid_move(cub, (int)(cub->player.pos.x - (cub->player.dir.x * cub->player.move_speed)) ,(int)cub->player.pos.y))
			cub->player.pos.x -= cub->player.dir.x * cub->player.move_speed;
		if (is_valid_move(cub , (int)(cub->player.pos.x),(int)(cub->player.pos.y - cub->player.dir.y * cub->player.move_speed)))
			cub->player.pos.y -= cub->player.dir.y * cub->player.move_speed;
		return ;
	}
	if (is_valid_move(cub, (int)(cub->player.pos.x + (cub->player.dir.x * cub->player.move_speed)) ,(int)cub->player.pos.y))
		cub->player.pos.x += cub->player.dir.x * cub->player.move_speed;
	if (is_valid_move(cub , (int)(cub->player.pos.x),(int)(cub->player.pos.y + cub->player.dir.y * cub->player.move_speed)))
		cub->player.pos.y += cub->player.dir.y * cub->player.move_speed;
}

void	move_left_and_right(t_cub *cub, int dir)
{
	if (dir == -1)
	{
		if (is_valid_move(cub, (int)(cub->player.pos.x - cub->player.plan.x * cub->player.move_speed), (int)(cub->player.pos.y)))
			cub->player.pos.x -= cub->player.plan.x * cub->player.move_speed;
		if (is_valid_move(cub, (int)(cub->player.pos.x), (int)(cub->player.pos.y - cub->player.plan.y * cub->player.move_speed)))
			cub->player.pos.y -= cub->player.plan.y * cub->player.move_speed;
		return ;
	}
	if (is_valid_move(cub, (int)(cub->player.pos.x + cub->player.plan.x * cub->player.move_speed), (int)(cub->player.pos.y)))
		cub->player.pos.x += cub->player.plan.x * cub->player.move_speed;
	if (is_valid_move(cub, (int)(cub->player.pos.x), (int)(cub->player.pos.y + cub->player.plan.y * cub->player.move_speed)))
			cub->player.pos.y += cub->player.plan.y * cub->player.move_speed;
}

void update_door(t_doors *door, t_cub *cub)
{
	if (!door)
		return ;
	float speed = 1.0;
	if (door->type == SLIDE_UP)
	{
		if (door->state == OPENING)
		{
			door->height -= 0.05 * speed;
			if (door->height <= 0.01)
			{
				door->height = 0.01;
				door->state = OPEN;
			}
		}
		else if (door->state == CLOSING)
		{
			door->height += 0.05 * speed;
			if (door->height >= 1.0)
			{
				door->height = 1.0;
				door->state = CLOSE;
			}
		}
	}
	else
	{
		if (door->state == OPENING)
		{
			door->door = cub->open_hidden_png;
			door->state = OPEN;
		}
		else if (door->state == CLOSING)
		{
			door->door = cub->close_hidden_png;
			door->state = CLOSE;
		}
	}
}

void draw_filled_circle(mlx_image_t *image, int center_x, int center_y, int radius, uint32_t color)
{
    for (int y = -radius; y <= radius; y++)
    {
        for (int x = -radius; x <= radius; x++)
        {
            if (x * x + y * y <= radius * radius)
            {
                int draw_x = center_x + x;
                int draw_y = center_y + y;
                if (draw_x >= 0 && draw_x < (int)image->width && 
                    draw_y >= 0 && draw_y < (int)image->height)
                    mlx_put_pixel(image, draw_x, draw_y, color);
            }
        }
    }
}

void draw_circle_border(mlx_image_t *image, int center_x, int center_y, int radius, uint32_t color)
{
    for (int y = -radius; y <= radius; y++)
    {
        for (int x = -radius; x <= radius; x++)
        {
            int dist = x * x + y * y;
            if (dist <= radius * radius && dist >= (radius - 2) * (radius - 2))
            {
                int draw_x = center_x + x;
                int draw_y = center_y + y;
                if (draw_x >= 0 && draw_x < (int)image->width && 
                    draw_y >= 0 && draw_y < (int)image->height)
                {
                    mlx_put_pixel(image, draw_x, draw_y, color);
                }
            }
        }
    }
}

void draw_tile(mlx_image_t *image, float x, float y, float tile_size, uint32_t color, 
               float center_x, float center_y, float max_radius)
{
    int start_x = (int)(x * tile_size);
    int start_y = (int)(y * tile_size);
    
    for (int i = 0; i < (int)tile_size; i++)
    {
        for (int j = 0; j < (int)tile_size; j++)
        {
            int pixel_x = start_x + i;
            int pixel_y = start_y + j;
            
            // Calculate distance from center of minimap
            float dx = pixel_x - center_x;
            float dy = pixel_y - center_y;
            float distance = sqrtf(dx * dx + dy * dy);
            
            if (distance <= max_radius)
            {
                if (pixel_x >= 0 && pixel_x < (int)image->width && 
                    pixel_y >= 0 && pixel_y < (int)image->height)
                {
                    mlx_put_pixel(image, pixel_x, pixel_y, color);
                }
            }
        }
    }
}

void draw_minimap(t_cub *cub)
{
    cub->mmap.radius = cub->minimap->width / 2.0;
    cub->mmap.tile_size =  8;   // Size of each tile
    cub->mmap.radar_radius = cub->mmap.radius / cub->mmap.tile_size;
    
    cub->mmap.center.x = cub->minimap->width / 2.0;
    cub->mmap.center.y = cub->minimap->height / 2.0;
    
    // ft_memset(cub->minimap->pixels, 0, sizeof(uint32_t) * (cub->minimap->width * cub->minimap->height));
    // ft_memset(cub->minimap->pixels, 0, cub->minimap->width * cub->minimap->height * sizeof(uint32_t));
    
    float player_x = cub->player.pos.x;
    float player_y = cub->player.pos.y;
    draw_filled_circle(cub->minimap, cub->mmap.center.x, cub->mmap.center.y, cub->mmap.radius, 0x222222B4);
    
    float offset_x = cub->mmap.center.x / cub->mmap.tile_size - player_x;
    float offset_y = cub->mmap.center.y / cub->mmap.tile_size - player_y;
    
    // Draw the visible tiles
    for (int y = (int)(player_y - cub->mmap.radar_radius); y <= (int)(player_y + cub->mmap.radar_radius); y++)
    {
        for (int x = (int)(player_x - cub->mmap.radar_radius); x <= (int)(player_x + cub->mmap.radar_radius); x++)
        {
            if (y >= 0 && y < cub->map.height && x >= 0 && x < ft_strlen(cub->map.map[y]))
            {
                char tile = cub->map.map[y][x];
                uint32_t tile_color;

                if (tile == '1')
                  tile_color = BLUE;
                else if (tile == '0')
                  tile_color = WHITE;
                else if (tile == 'P' || tile == 'H')
                  tile_color = BROWN;
                else if (tile == 'F')
                  tile_color = GREEN;
                else
                    continue;
                
                draw_tile(cub->minimap, 
                         x + offset_x, 
                         y + offset_y, 
                         cub->mmap.tile_size, 
                         tile_color,
                         cub->mmap.center.x,
                         cub->mmap.center.y,
                         cub->mmap.radius);
            }
        }
    }
    draw_filled_circle(cub->minimap, cub->mmap.center.x, cub->mmap.center.y, 4, 0x800080FF);
    draw_circle_border(cub->minimap, cub->mmap.center.x, cub->mmap.center.y, cub->mmap.radius, BLACK);
}

void	loading_screen(t_cub *cub)
{
	for (int x = 0; x < WIDTH; x++)
	{
		cub->game.element.tex_x = (int)((float)x * cub->game.tex->width / WIDTH);
		for (int y = 0; y < HEIGHT; y++)
		{
			cub->game.element.tex_y = (int)((float)y * cub->game.tex->height / HEIGHT);
			if (cub->game.element.tex_y >= 0 && (uint32_t)cub->game.element.tex_y < cub->game.tex->height
				&& cub->game.element.tex_x >= 0 && (uint32_t)cub->game.element.tex_x < cub->game.tex->width)
			{
				cub->game.element.colors.pixel = &cub->game.tex->pixels[(cub->game.element.tex_y * cub->game.tex->width + cub->game.element.tex_x) * 4];
				cub->game.element.colors.red = cub->game.element.colors.pixel[0];
				cub->game.element.colors.green = cub->game.element.colors.pixel[1];
				cub->game.element.colors.blue = cub->game.element.colors.pixel[2];
				cub->game.element.colors.alpha = cub->game.element.colors.pixel[3];
				cub->game.element.color = ((cub->game.element.colors.red << 24) | (cub->game.element.colors.green << 16)
							| (cub->game.element.colors.blue << 8) | (cub->game.element.colors.alpha));
				if (cub->game.element.colors.alpha > 0)
					mlx_put_pixel(cub->img, x, y, cub->game.element.color);
			}
		}
	}
}

void	cast_ray(t_cub *cub)
{
	cub->ray.camera_x = 2 * (WIDTH / 2.0) / (double)WIDTH - 1;
	cub->ray.ray_dir.x = cub->player.dir.x + cub->player.plan.x * cub->ray.camera_x;
	cub->ray.ray_dir.y = cub->player.dir.y + cub->player.plan.y * cub->ray.camera_x;
	cub->ray.map_pos.x = (int)cub->player.pos.x;
	cub->ray.map_pos.y = (int)cub->player.pos.y;
	cub->ray.delta_dist.x = fabs(1 / cub->ray.ray_dir.x);
	cub->ray.delta_dist.y = fabs(1 / cub->ray.ray_dir.y);
	if (cub->ray.ray_dir.x < 0)
	{
		cub->ray.step.x = -1;
		cub->ray.side_dist.x = (cub->player.pos.x - cub->ray.map_pos.x) * cub->ray.delta_dist.x;
	}
	else
	{
		cub->ray.step.x = 1;
		cub->ray.side_dist.x = (cub->ray.map_pos.x + 1.0 - cub->player.pos.x) * cub->ray.delta_dist.x;
	}
	if (cub->ray.ray_dir.y < 0)
	{
		cub->ray.step.y = -1;
		cub->ray.side_dist.y = (cub->player.pos.y - cub->ray.map_pos.y) * cub->ray.delta_dist.y;
	}
	else
	{
		cub->ray.step.y = 1;
		cub->ray.side_dist.y = (cub->ray.map_pos.y + 1.0 - cub->player.pos.y) * cub->ray.delta_dist.y;
	}
	cub->ray.hit = 0;
	while (!cub->ray.hit)
	{
		if (cub->ray.side_dist.x < cub->ray.side_dist.y)
		{
			cub->ray.side_dist.x += cub->ray.delta_dist.x;
			cub->ray.map_pos.x += cub->ray.step.x;
			cub->ray.side = HIT_VER;
		}
		else
		{
			cub->ray.side_dist.y += cub->ray.delta_dist.y;
			cub->ray.map_pos.y += cub->ray.step.y;
			cub->ray.side = HIT_HOR;
		}
		if (cub->map.map[cub->ray.map_pos.y][cub->ray.map_pos.x] == '1' || cub->map.map[cub->ray.map_pos.y][cub->ray.map_pos.x] == 'P' || cub->map.map[cub->ray.map_pos.y][cub->ray.map_pos.x] == 'H')
			cub->ray.hit = 1;
		if (cub->map.map[cub->ray.map_pos.y][cub->ray.map_pos.x] == 'F')
		{
			cub->ray.hit = 1;
			cub->tr = 1;
		}			
	}
}

int	get_num(t_doors *door)
{
	t_doors	*tmp = door;
	double	ds = INT32_MAX;
	int		num = -1;

	while (tmp)
	{
		if (tmp->type == SPRITE)
		{
			if (tmp->sprite.distance < ds && tmp->sprite.distance >= 0.0)
			{
				ds = tmp->sprite.distance;
				num = tmp->sprite.num;
			}
		}
		tmp = tmp->next;
	}
	return (num);
}

void	reduce_health(t_cub *cub, int num)
{
	t_doors	*tmp = cub->doors;

	while (tmp)
	{
		if (tmp->type == SPRITE && tmp->sprite.num == num && tmp->sprite.health >= 0)
		{
			tmp->sprite.health--;
			if (tmp->sprite.health == 0)
			{
				cub->map.map[(int)tmp->sprite.y][(int)tmp->sprite.x] = '0';
				tmp->sprite.health--;
			}
		}
		tmp = tmp->next;
	}
}

void	hooks(void *param)
{
	t_cub	*cub;

	cub = (t_cub *)param;
	raycast(cub);
	draw_minimap(cub);
	pthread_mutex_lock(&cub->game.load_mutex);
	if (cub->game.loading_complete == STATE_LOADING)
		loading_screen(cub);
	else
	{
		draw_crosshair(cub);
		if (cub->reload.check == 1)
			reload_weapon(cub);
		else if (cub->shot[cub->sp - 1].check == 1)
			render_shot(cub);
		else if (cub->move[cub->val].tr == 1)
			render_move(cub);
		else if (cub->hands[cub->sp - 1].tr == 0)
			render_hands(cub);
		else if (cub->hands[cub->sp - 1].tr == 1)
			render_weapon(cub);
	}
	pthread_mutex_unlock(&cub->game.load_mutex);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_ESCAPE))
	{
		mlx_close_window(cub->mlx);
        mlx_delete_image(cub->mlx, cub->img);
        mlx_delete_image(cub->mlx, cub->minimap);
		mlx_terminate(cub->mlx);
		clean_cub(cub);
		exit(EXIT_SUCCESS);
	}
	t_doors *last = get_last_door(cub->doors);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_O) && last && last->state == CLOSE)
	{
		if (last->distance >= 0 && last->distance < 2)
			last->state = OPENING;
	}
	if (mlx_is_key_down(cub->mlx, MLX_KEY_C) && last && last->state == OPEN)
	{
		if (last->distance >= 0 && last->distance < 2)
			last->state = CLOSING;
	}
	update_door(last, cub);
	pthread_mutex_lock(&cub->game.load_mutex);
	if (cub->game.loading_complete == STATE_RUNNING)
	{

		if (mlx_is_key_down(cub->mlx, MLX_KEY_W))
			move_player_up_down(cub, 1);
		if (mlx_is_key_down(cub->mlx, MLX_KEY_S))
			move_player_up_down(cub, -1);
		if (mlx_is_key_down(cub->mlx, MLX_KEY_A))
			move_left_and_right(cub, -1);
		if (mlx_is_key_down(cub->mlx, MLX_KEY_D))
			move_left_and_right(cub, 1);
		if (mlx_is_key_down(cub->mlx, MLX_KEY_RIGHT))
			rotate(cub, cub->player.rot_speed);
		if (mlx_is_key_down(cub->mlx, MLX_KEY_LEFT))
			rotate(cub, -cub->player.rot_speed);
		if (mlx_is_key_down(cub->mlx, MLX_KEY_1))
		{
			if (cub->sp != 1)
			{
				cub->val = 0;
				cub->move[0].tr = 1;
			}
			cub->sp = 1;
		}
		if (mlx_is_key_down(cub->mlx, MLX_KEY_2))
		{
			if (cub->sp != 2)
			{
				cub->val = 1;
				cub->move[1].tr = 1;
			}
			cub->sp = 2;
		}
		if (mlx_is_key_down(cub->mlx, MLX_KEY_Y))
		{
			
			cub->hands[cub->sp - 1].tr = 1;
		}
		if (mlx_is_key_down(cub->mlx, MLX_KEY_TAB))
		{
			if (cub->check == 0)
			{
				mlx_set_cursor_mode(cub->mlx, MLX_MOUSE_DISABLED);
				cub->check = 1;
			}
			else if (cub->check == 1)
			{
				mlx_set_cursor_mode(cub->mlx, MLX_MOUSE_NORMAL);
				cub->check = 0;
			}
		}
		if (mlx_is_mouse_down(cub->mlx, MLX_MOUSE_BUTTON_LEFT))
		{
			cub->shot[cub->sp - 1].check = 1;
			cub->num = get_num(cub->doors);
			cast_ray(cub);
			if (cub->tr == 1 && cub->animation == 1)
			{
				reduce_health(cub, cub->num);
				cub->tr = 0;
				cub->animation = 0;
			}
		}
		if (mlx_is_key_down(cub->mlx, MLX_KEY_R) || cub->reload.reload == 0)
		{
			if (cub->sp == 2 && cub->reload.reload < 12)
			{
				cub->reload.check = 1;
				cub->reload.reload = 12;
			}
		}
		handle_mouse(cub);
	}
	pthread_mutex_unlock(&cub->game.load_mutex);
	rays_clear(cub->doors);
}
