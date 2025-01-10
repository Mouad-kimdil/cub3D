/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 23:15:36 by hel-asli          #+#    #+#             */
/*   Updated: 2025/01/10 12:37:36 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3D_bonus.h"

void print_cub(t_cub *cub)
{
    printf("\e[0;31m");
    printf("--------------------------------------------\n");
    printf("no : [%s]\n", cub->textures.north.path);
    printf("so : [%s]\n", cub->textures.south.path);
    printf("ea : [%s]\n", cub->textures.west.path);
    printf("we : [%s]\n", cub->textures.east.path);
    printf("ceil : [%s]\n", cub->textures.ceil.path);
    printf("floor : [%s]\n", cub->textures.floor.path);
    if (cub->map.map)
    {
        for (int i = 0; cub->map.map[i]; i++)
            printf("[%s]\n", cub->map.map[i]);
    }
    else
        printf("map : (null)\n");
    printf("--------------------------------------------\n");
    printf("\e[0;37m");
}

double	*set_val(double x1, double x2, double x3, double x4)
{
	double	*arr;

	arr = malloc(sizeof(double) * 4);
	arr[0] = x1;
	arr[1] = x2;
	arr[2] = x3;
	arr[3] = x4;
	return (arr);
}

void	set_direction(t_cub *cub)
{
	cub->direction.dir = ft_strdup("NSEW");
	cub->direction.dir_x = set_val(0, 0, 1, -1);
	cub->direction.dir_y = set_val(-1, 1, 0, 0);
	cub->direction.plane_x = set_val(0.70, -0.70, 0, 0);
	cub->direction.plane_y = set_val(0, 0, 0.70, -0.70);
}

void	set_player_dir(t_cub *cub, char dir, int x, int y)
{
	int	i;

	cub->player.pos.x = x + 0.5;
	cub->player.pos.y = y + 0.5;
	cub->map.map[y][x] = '0';
	i = 0;
	while (i < 4)
	{
		if (dir == cub->direction.dir[i])
		{
			cub->player.dir.x = cub->direction.dir_x[i];
			cub->player.dir.y = cub->direction.dir_y[i];
			cub->player.plan.x = cub->direction.plane_x[i];
			cub->player.plan.y = cub->direction.plane_y[i];
			break ;
		}
		i++;
	}
}

void    find_player(t_cub *cub)
{
	int		x;
	int		y;
	char	dir;
    int     f;

	y = 0;
    f = 0;
    cub->player.move_speed = 0.1;
    cub->player.rot_speed = 0.1;
	while (cub->map.map[y])
	{
		x = 0;
		while (cub->map.map[y][x])
		{
			dir	= cub->map.map[y][x];
			if (dir == 'N' || dir == 'S' || dir == 'E' || dir == 'W')
            {
				set_player_dir(cub, dir, x, y);
                f = 1;
                break;
            }
			x++;
		}
        if (f)
            break ;
		y++;
	}
}

void    raycast(t_cub *cub)
{
	int	ray;
    double wx;
	int	y;
    mlx_texture_t *t;

	ray = 0;
	while (ray < WIDTH)
	{
		cub->raycast.camera_x = 2 * ray / (float)WIDTH - 1;
		cub->raycast.ray_dir.x = cub->player.dir.x + cub->player.plan.x * cub->raycast.camera_x;
		cub->raycast.ray_dir.y = cub->player.dir.y + cub->player.plan.y * cub->raycast.camera_x;
		cub->raycast.map_pos.x = (int)cub->player.pos.x;
		cub->raycast.map_pos.y = (int)cub->player.pos.y;
		cub->raycast.delta_dist.x = sqrt(1 + (cub->raycast.ray_dir.y * cub->raycast.ray_dir.y) / (cub->raycast.ray_dir.x * cub->raycast.ray_dir.x));
		cub->raycast.delta_dist.y = sqrt(1 + (cub->raycast.ray_dir.x * cub->raycast.ray_dir.x) / (cub->raycast.ray_dir.y * cub->raycast.ray_dir.y));
		cub->raycast.hit = 0;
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
		}
		cub->raycast.line_height = (int)(HEIGHT / cub->raycast.perp_wall_dist);
		cub->raycast.draw_start = -cub->raycast.line_height / 2 + HEIGHT / 2;
		if (cub->raycast.draw_start < 0)
			cub->raycast.draw_start = 0;
		cub->raycast.draw_end = cub->raycast.line_height / 2 + HEIGHT / 2;
		if (cub->raycast.draw_end >= HEIGHT)
			cub->raycast.draw_end = HEIGHT - 1;
		if (cub->raycast.side == 0)
			cub->raycast.perp_wall_dist = (cub->raycast.map_pos.x - cub->player.pos.x + (1 - cub->raycast.step.x) / 2) / cub->raycast.ray_dir.x;
		else
			cub->raycast.perp_wall_dist = (cub->raycast.map_pos.y - cub->player.pos.y + (1 - cub->raycast.step.y) / 2) / cub->raycast.ray_dir.y;
        if (cub->raycast.side == 0)
            wx  = cub->player.pos.y + (cub->raycast.perp_wall_dist * cub->raycast.ray_dir.y);          
        else
            wx = cub->player.pos.x + (cub->raycast.perp_wall_dist * cub->raycast.ray_dir.x);
        wx -= floor(wx);
        if (cub->raycast.side == 0)
        {
            if (cub->raycast.ray_dir.x > 0)
                t = cub->textures.east.png_texture;
            else
                t = cub->textures.west.png_texture;
        }
        else
        {
            if (cub->raycast.ray_dir.y > 0)
                t = cub->textures.south.png_texture;
            else
                t = cub->textures.north.png_texture;
        }
        long tx = (wx * t->width);
        if (cub->raycast.side == 0 && cub->raycast.ray_dir.x > 0)
            tx = t->width - tx - 1;
        if (cub->raycast.side == 1 && cub->raycast.ray_dir.y < 0)
            tx = t->width - tx - 1;
        double step = 1.0 * t->height / cub->raycast.line_height;
        double tex_pos = (cub->raycast.draw_start - HEIGHT / 2 + cub->raycast.line_height / 2) * step;
        y = cub->raycast.draw_start;
		while (y < cub->raycast.draw_end)
		{
            long tex_y = ((int)tex_pos) % t->height;
            if (tex_y < 0)
                tex_y += t->height;

            tex_pos += step;
            if (tx >= 0 && tx < (long)t->width && tex_y >= 0 && tex_y < (long)t->height)
            {
                uint8_t *pixel = &t->pixels[(tex_y * t->width + tx) * 4];
                uint32_t color = (pixel[0] << 24) | (pixel[1] << 16) | (pixel[2] << 8) | pixel[3];
                mlx_put_pixel(cub->img, ray, y, color);
            }
            y++;
        }
		ray++;
	}
}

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


void	handle_mouse(t_cub *cub)
{
	static int	old_mouse_x;
	int			mouse_x;
	int			mouse_y;
	int			delta_x;

	mlx_get_mouse_pos(cub->mlx, &mouse_x, &mouse_y);
	delta_x = mouse_x - old_mouse_x;
	if (delta_x > 0)
		rotate(cub, cub->player.rot_speed + 0.1);
	else if (delta_x < 0)
		rotate(cub, -cub->player.rot_speed - 0.1);
	old_mouse_x = mouse_x;
}

void	move_player_up_down(t_cub *cub, int dir)
{
	if (dir == -1)
	{
		if (cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x - cub->player.dir.x * cub->player.move_speed)] != '1')
			cub->player.pos.x -= cub->player.dir.x * cub->player.move_speed;
		if (cub->map.map[(int)(cub->player.pos.y - cub->player.dir.y * cub->player.move_speed)][(int)(cub->player.pos.x)] != '1')
			cub->player.pos.y -= cub->player.dir.y * cub->player.move_speed;
		return ;
	}
	if (cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x + cub->player.dir.x * cub->player.move_speed)] != '1')
		cub->player.pos.x += cub->player.dir.x * cub->player.move_speed;
	if (cub->map.map[(int)(cub->player.pos.y + cub->player.dir.y * cub->player.move_speed)][(int)(cub->player.pos.x)] != '1')
		cub->player.pos.y += cub->player.dir.y * cub->player.move_speed;
}

void	move_left_and_right(t_cub *cub, int dir)
{
	if (dir == -1)
	{
		if (cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x - cub->player.plan.x * cub->player.move_speed)] != '1')
			cub->player.pos.x -= cub->player.plan.x * cub->player.move_speed;
		if (cub->map.map[(int)(cub->player.pos.y - cub->player.plan.y * cub->player.move_speed)][(int)(cub->player.pos.x)] != '1')
			cub->player.pos.y -= cub->player.plan.y * cub->player.move_speed;
		return ;
	}
	if (cub->map.map[(int)(cub->player.pos.y)][(int)(cub->player.pos.x + cub->player.plan.x * cub->player.move_speed)] != '1')
		cub->player.pos.x += cub->player.plan.x * cub->player.move_speed;
	if (cub->map.map[(int)(cub->player.pos.y + cub->player.plan.y * cub->player.move_speed)][(int)(cub->player.pos.x)] != '1')
		cub->player.pos.y += cub->player.plan.y * cub->player.move_speed;
}

void	hooks(void *param)
{
	t_cub	*cub;

	cub = (t_cub *)param;
	ft_memset(cub->img->pixels, 0, WIDTH * HEIGHT * sizeof(uint32_t));
	if (mlx_is_key_down(cub->mlx, MLX_KEY_ESCAPE))
	{
		mlx_close_window(cub->mlx);
        mlx_delete_image(cub->mlx, cub->img);
		mlx_terminate(cub->mlx);
		clean_cub(cub);
		exit(EXIT_SUCCESS);
	}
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
    handle_mouse(cub);
    img_prepare(cub);
	raycast(cub);
	mlx_image_to_window(cub->mlx, cub->img, 0, 0);
}

int get_rgb(t_color *color)
{
    return (color->r << 24 | color->g << 16 | color->b << 8 | 0xFF);
}
void load_text(t_cub *cub)
{
    cub->textures.north.png_texture = mlx_load_png(cub->textures.north.path);
    cub->textures.south.png_texture = mlx_load_png(cub->textures.south.path);
    cub->textures.east.png_texture = mlx_load_png(cub->textures.east.path);
    cub->textures.west.png_texture = mlx_load_png(cub->textures.west.path);
    if (!cub->textures.north.png_texture || !cub->textures.south.png_texture || !cub->textures.east.png_texture || !cub->textures.west.png_texture)
        ft_error(cub, 1);
}

void clean_text(t_cub *cub)
{
    mlx_delete_texture(cub->textures.east.png_texture);
    mlx_delete_texture(cub->textures.west.png_texture);
    mlx_delete_texture(cub->textures.north.png_texture);
    mlx_delete_texture(cub->textures.south.png_texture);
}

void draw_line(t_cub *cub, int y, uint32_t color)
{
    int i = 0;
    while (i < WIDTH)
    {
        mlx_put_pixel(cub->img, i, y, color);
        i++;
    }
}

void img_prepare(t_cub *cub)
{
    int y = 0;
    
    while (y < HEIGHT / 2)
    {
        draw_line(cub, y, 0x0000FFFF);
        y++;   
    }
    while (y < HEIGHT)
    {
        draw_line(cub, y, 0x00FF00FF);
        y++;
    }
}

int main(int ac, char **av)
{
    t_cub   cub;

    basic_parse(&cub, ac, av);
    read_map(&cub);
    parse_map_content(&cub);
    load_text(&cub);
    set_direction(&cub);
    find_player(&cub);
    cub.mlx = mlx_init(WIDTH, HEIGHT, "cub3D", false);
    if (!cub.mlx)
        ft_error(&cub, 1);
    print_cub(&cub);
    cub.img = mlx_new_image(cub.mlx, WIDTH, HEIGHT);
    if (!cub.img)
        ft_error(&cub, 1);
    mlx_loop_hook(cub.mlx, hooks, &cub);
    mlx_loop(cub.mlx);
    mlx_delete_image(cub.mlx, cub.img);
    clean_text(&cub);
    mlx_terminate(cub.mlx);
    clean_cub(&cub);
    return (0);
}
