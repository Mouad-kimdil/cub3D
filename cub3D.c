/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 23:15:36 by hel-asli          #+#    #+#             */
/*   Updated: 2025/01/04 19:25:30 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

int check_rgb(char *str)
{
    int i = 0;
    int j = 0;
    while (str[i])
    {
        if (str[i] == ',')
            j++;
        i++;
    }
    if (j != 2)
        return (1);
    return (0);
}

int big_num(char *num)
{
    int i;
    int j;

    i = 0;
    j = 0;
    while (num[i] && num[i] == '0')
    {
        i++;
    }
    while (num[i])
    {
        i++;
        j++;
    }
    if (j > 3)
        return (1);
    return (0);
}

void check_color(t_cub *cub, char **rgb)
{
    int i;

    i = 0;
    while (rgb[i])
    {
        if (!only_digit(rgb[i]))
            ft_exit("Error :\n rgb is 3 number >= 0 && <= 255\n", cub, 1);
        if (big_num(rgb[i]))
            ft_exit("Error :\n number to big for RGB\n", cub, 1);
        i++;
    }

}

int color_set(t_cub *cub, t_color *color, char *clean_line)
{
    int i = 0;
    char **sp;

    if (check_rgb(clean_line))
        ft_exit("Error :\n invalid ceil or floor value\n", cub, 1);
    sp = ft_splitv2(clean_line, ',');
    free(clean_line);
    if (!sp)
        ft_exit(MALLOC_FAILURE, cub, 1);
    if (arr_len(sp) != 3)
        ft_exit("Ceil && floor must have 3 int >= 0 && <= 255 rgb\n", cub, 1);
    check_color(cub, sp);
    int rgb[4];
    while (sp[i])
    {
        rgb[i] = atoi(sp[i]);
        i++;
    }
    color->r = rgb[0];
    color->g = rgb[1];
    color->b = rgb[2];
    arr_free(sp);
    return (0);
}

int only_map_chars(char *str)
{
    int i;

    i = 0;
    while (str[i])
    {
        if (!str_include("10NSWEPA \t\n", str[i]))
            return (1);
        i++;
    }
    return (0);
}

int set_grid(t_map *map)
{
    map->map = add_arr(map->map, map->line);
    free_line(&map->line);
    while (true)
    {
        map->line = get_next_line(map->fd);
        if (!map->line)
            break;
        if (empty_line(map->line))
            return (free_line(&map->line), 0);
        map->map = add_arr(map->map, map->line);
        if (only_map_chars(map->line))
            return (free_line(&map->line), 1);
        free_line(&map->line);
    }
    return (0);
}

void set_info_helper(char *value, t_cub *cub, char *key)
{
    if (!ft_strncmp(key, "NO", 2))
        cub->map.north_texture = value;
    else if (!ft_strncmp(key, "SO", 2))
        cub->map.south_texture = value;
    else if (!ft_strncmp(key, "WE", 2))
        cub->map.west_texture = value;
    else if (!ft_strncmp(key, "EA", 2))
        cub->map.east_texture = value;
    else if (!ft_strncmp(key, "F", 2))
    {
        if (color_set(cub, &cub->map.floor, value) == 2)
            ft_exit("Map Not Valid", cub, 1);
    }
    else if (!ft_strncmp(key, "C", 2))
    {
        if (color_set(cub, &cub->map.ceil, value) == 2)
            ft_exit("Map Not Valid", cub, 1);
    }
}

int check_text_ext(char *text)
{
    char *valid_ext[3] = {".png", ".ext", NULL};
    int i = 0;
    while (valid_ext[i])
    {
        if (!check_extension(text, valid_ext[i]))
            return (0);
        i++;
    }
    return (1);
}

int set_info(char **key, char *line, t_cub * cub, int f)
{
    char *text = rm_new_line(cub, line); 
    if (!text)
        ft_exit("Error\n", cub, 1);
    if (f)
    {
        if (check_text_ext(text))
            return (free(text), 0);
        set_info_helper(text, cub, *key);
        *key = "";
    }
    else if (!f)
    {
        set_info_helper(text, cub, *key);
        *key = "";
    }
    return (1);
}

int check_rest(t_map *map)
{
    while (true)
    {
        map->line =get_next_line(map->fd);
        if (!map->line)
            break;
        if (!empty_line(map->line))
            return (free_line(&map->line), 1);
        free_line(&map->line);
    }
    return (0);
}

void comp_read(t_cub *cub, t_map *map)
{
    if (set_grid(map))
        ft_exit("Error :\n InValid Char In Map\n", cub, 1);
    if (check_rest(map))
        ft_exit("Error :\n InValid Map Content expec (TEXT ->  CL -> MAP)\n", cub, 1);  
}


void read_map(t_cub *cub)
{
    int i;

    i = 0;
    while (true)
    {
        cub->map.line = get_next_line(cub->map.fd);
        if (!cub->map.line)
            ft_exit(INVALID_MAP, cub, 1);
        else if (empty_line(cub->map.line))
        {
            free_line(&cub->map.line);
            continue ;
        }
        else if (only_one(cub->map.line))
            break ;
        if (check_line(cub, &cub->map, cub->map.line))
        {
            free_line(&cub->map.line);
            ft_exit("Error :\n Map Not Valid (Texture || Color) Prob\n", cub, 1);
        }
        (1) && (free_line(&cub->map.line), i++);
    }
    if (i != 6)
    {
        free_line(&cub->map.line);
        ft_exit("Map :Not Valid (Texutre || Color) Pro\n", cub, 1);
    }
    comp_read(cub, &cub->map);
}

void print_cub(t_cub *cub)
{
    printf("\e[0;31m");
    printf("--------------------------------------------\n");
    printf("color ceil : %d-%d-%d\n",cub->map.ceil.b, cub->map.ceil.g, cub->map.ceil.r);
    printf("color floor : %d-%d-%d\n", cub->map.floor.b, cub->map.floor.g, cub->map.floor.r);
    printf("no : [%s]\n", cub->map.north_texture);
    printf("so : [%s]\n", cub->map.south_texture);
    printf("ea : [%s]\n", cub->map.east_texture);
    printf("we : [%s]\n", cub->map.west_texture);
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

	cub->raycast.pos_x = x + 0.5;
	cub->raycast.pos_y = y + 0.5;
	cub->map.map[y][x] = '0';
	i = 0;
	while (i < 4)
	{
		if (dir == cub->direction.dir[i])
		{
			cub->raycast.dir_x = cub->direction.dir_x[i];
			cub->raycast.dir_y = cub->direction.dir_y[i];
			cub->raycast.plane_x = cub->direction.plane_x[i];
			cub->raycast.plane_y = cub->direction.plane_y[i];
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

	y = 0;
    cub->raycast.move_speed = 0.1;
    cub->raycast.rot_speed = 0.1;
	while (cub->map.map[y])
	{
		x = 0;
		while (cub->map.map[y][x])
		{
			dir	= cub->map.map[y][x];
			if (dir == 'N' || dir == 'S' || dir == 'E' || dir == 'W')
				set_player_dir(cub, dir, x, y);
			x++;
		}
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
		cub->raycast.ray_dir_x = cub->raycast.dir_x + cub->raycast.plane_x * cub->raycast.camera_x;
		cub->raycast.ray_dir_y = cub->raycast.dir_y + cub->raycast.plane_y * cub->raycast.camera_x;
		cub->raycast.map_x = (int)cub->raycast.pos_x;
		cub->raycast.map_y = (int)cub->raycast.pos_y;
		cub->raycast.delta_dist_x = sqrt(1 + (cub->raycast.ray_dir_y * cub->raycast.ray_dir_y) / (cub->raycast.ray_dir_x * cub->raycast.ray_dir_x));
		cub->raycast.delta_dist_y = sqrt(1 + (cub->raycast.ray_dir_x * cub->raycast.ray_dir_x) / (cub->raycast.ray_dir_y * cub->raycast.ray_dir_y));
		cub->raycast.hit = 0;
        cub->raycast.tr = 0;
		if (cub->raycast.ray_dir_x < 0)
		{
			cub->raycast.step_x = -1;
			cub->raycast.side_dist_x = (cub->raycast.pos_x - cub->raycast.map_x) * cub->raycast.delta_dist_x;
		}
		else
		{
			cub->raycast.step_x = 1;
			cub->raycast.side_dist_x = (cub->raycast.map_x + 1.0 - cub->raycast.pos_x) * cub->raycast.delta_dist_x;
		}
		if (cub->raycast.ray_dir_y < 0)
		{
			cub->raycast.step_y = -1;
			cub->raycast.side_dist_y = (cub->raycast.pos_y - cub->raycast.map_y) * cub->raycast.delta_dist_y;
		}
		else
		{
			cub->raycast.step_y = 1;
			cub->raycast.side_dist_y = (cub->raycast.map_y + 1.0 - cub->raycast.pos_y) * cub->raycast.delta_dist_y;
		}
		while (!cub->raycast.hit)
		{
			if (cub->raycast.side_dist_x < cub->raycast.side_dist_y)
			{
				cub->raycast.side_dist_x += cub->raycast.delta_dist_x;
				cub->raycast.map_x += cub->raycast.step_x;
				cub->raycast.side = 0;
			}
			else
			{
				cub->raycast.side_dist_y += cub->raycast.delta_dist_y;
				cub->raycast.map_y += cub->raycast.step_y;
				cub->raycast.side = 1;
			}
			if (cub->map.map[cub->raycast.map_y][cub->raycast.map_x] == '1')
				cub->raycast.hit = 1;
            if (cub->map.map[cub->raycast.map_y][cub->raycast.map_x] == 'P')
            {
                cub->raycast.tr = 1;
                cub->raycast.hit = 1;
            }
		}
		cub->raycast.line_height = (int)(HEIGHT / cub->raycast.perp_wall_dist);
		cub->raycast.draw_start = -cub->raycast.line_height / 2 + HEIGHT / 2;
		if (cub->raycast.draw_start < 0)
			cub->raycast.draw_start = 0;
		cub->raycast.draw_end = cub->raycast.line_height / 2 + HEIGHT / 2;
		if (cub->raycast.draw_end >= HEIGHT)
			cub->raycast.draw_end = HEIGHT - 1;
		if (cub->raycast.side == 0)
			cub->raycast.perp_wall_dist = (cub->raycast.map_x - cub->raycast.pos_x + (1 - cub->raycast.step_x) / 2) / cub->raycast.ray_dir_x;
		else
			cub->raycast.perp_wall_dist = (cub->raycast.map_y - cub->raycast.pos_y + (1 - cub->raycast.step_y) / 2) / cub->raycast.ray_dir_y;
        if (cub->raycast.side == 0)
            wx  = cub->raycast.pos_y + (cub->raycast.perp_wall_dist * cub->raycast.ray_dir_y);          
        else
            wx = cub->raycast.pos_x + (cub->raycast.perp_wall_dist * cub->raycast.ray_dir_x);
        wx -= floor(wx);
        if (cub->raycast.side == 0)
        {
            if (cub->raycast.ray_dir_x > 0)
                t = cub->text.ea_text;
            else
                t = cub->text.we_text;
        }
        else
        {
            if (cub->raycast.ray_dir_y > 0)
                t = cub->text.so_text;
            else
                t = cub->text.no_text;
        }
        long tx = (wx * t->width);
        if (cub->raycast.side == 0 && cub->raycast.ray_dir_x > 0)
            tx = t->width - tx - 1;
        if (cub->raycast.side == 1 && cub->raycast.ray_dir_y < 0)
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

    old_dir_x = cub->raycast.dir_x;	
	cub->raycast.dir_x = cub->raycast.dir_x * cos(rot_speed) - cub->raycast.dir_y * sin(rot_speed);
	cub->raycast.dir_y = old_dir_x * sin(rot_speed) + cub->raycast.dir_y * cos(rot_speed);
	old_plane_x = cub->raycast.plane_x;
	cub->raycast.plane_x = cub->raycast.plane_x * cos(rot_speed) - cub->raycast.plane_y * sin(rot_speed);
	cub->raycast.plane_y = old_plane_x * sin(rot_speed) + cub->raycast.plane_y * cos(rot_speed);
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
		rotate(cub, cub->raycast.rot_speed + 0.1);
	else if (delta_x < 0)
		rotate(cub, -cub->raycast.rot_speed - 0.1);
	old_mouse_x = mouse_x;
}

void	move_player_up_down(t_cub *cub, int dir)
{
	if (dir == -1)
	{
		if (cub->map.map[(int)(cub->raycast.pos_y)][(int)(cub->raycast.pos_x - cub->raycast.dir_x * cub->raycast.move_speed)] != '1')
			cub->raycast.pos_x -= cub->raycast.dir_x * cub->raycast.move_speed;
		if (cub->map.map[(int)(cub->raycast.pos_y - cub->raycast.dir_y * cub->raycast.move_speed)][(int)(cub->raycast.pos_x)] != '1')
			cub->raycast.pos_y -= cub->raycast.dir_y * cub->raycast.move_speed;
		return ;
	}
	if (cub->map.map[(int)(cub->raycast.pos_y)][(int)(cub->raycast.pos_x + cub->raycast.dir_x * cub->raycast.move_speed)] != '1')
		cub->raycast.pos_x += cub->raycast.dir_x * cub->raycast.move_speed;
	if (cub->map.map[(int)(cub->raycast.pos_y + cub->raycast.dir_y * cub->raycast.move_speed)][(int)(cub->raycast.pos_x)] != '1')
		cub->raycast.pos_y += cub->raycast.dir_y * cub->raycast.move_speed;
}

void	move_left_and_right(t_cub *cub, int dir)
{
	if (dir == -1)
	{
		if (cub->map.map[(int)(cub->raycast.pos_y)][(int)(cub->raycast.pos_x - cub->raycast.plane_x * cub->raycast.move_speed)] != '1')
			cub->raycast.pos_x -= cub->raycast.plane_x * cub->raycast.move_speed;
		if (cub->map.map[(int)(cub->raycast.pos_y - cub->raycast.plane_y * cub->raycast.move_speed)][(int)(cub->raycast.pos_x)] != '1')
			cub->raycast.pos_y -= cub->raycast.plane_y * cub->raycast.move_speed;
		return ;
	}
	if (cub->map.map[(int)(cub->raycast.pos_y)][(int)(cub->raycast.pos_x + cub->raycast.plane_x * cub->raycast.move_speed)] != '1')
		cub->raycast.pos_x += cub->raycast.plane_x * cub->raycast.move_speed;
	if (cub->map.map[(int)(cub->raycast.pos_y + cub->raycast.plane_y * cub->raycast.move_speed)][(int)(cub->raycast.pos_x)] != '1')
		cub->raycast.pos_y += cub->raycast.plane_y * cub->raycast.move_speed;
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
		rotate(cub, cub->raycast.rot_speed);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_LEFT))
		rotate(cub, -cub->raycast.rot_speed);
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
    cub->text.no_text = mlx_load_png(cub->map.north_texture);
    cub->text.so_text = mlx_load_png(cub->map.south_texture);
    cub->text.ea_text = mlx_load_png(cub->map.east_texture);
    cub->text.we_text = mlx_load_png(cub->map.west_texture);
    if (!cub->text.no_text || !cub->text.so_text || !cub->text.ea_text || !cub->text.we_text)
        ft_error(cub, 1);
    cub->ceil_color = get_rgb(&cub->map.ceil); 
    cub->floor_color = get_rgb(&cub->map.floor); 
}

void clean_text(t_cub *cub)
{
    mlx_delete_texture(cub->text.ea_text);
    mlx_delete_texture(cub->text.we_text);
    mlx_delete_texture(cub->text.no_text);
    mlx_delete_texture(cub->text.so_text);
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
        draw_line(cub, y, cub->ceil_color);
        y++;   
    }
    while (y < HEIGHT)
    {
        draw_line(cub, y, cub->floor_color);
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
