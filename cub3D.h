/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shisui <shisui@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 23:02:14 by hel-asli          #+#    #+#             */
/*   Updated: 2024/12/27 03:32:24 by shisui           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <math.h>
# include <string.h>
# include "get_next_line/get_next_line.h"
# include "MLX42/include/MLX42/MLX42.h"

# define MSG_ERR "expected : ./cub3D <map.cub>\n"

# define WIDTH 1000
# define HEIGHT 1000

typedef struct s_color
{
	int r;
	int g;
	int b;
	int a;
}	t_color;

typedef struct s_map
{
	char         **map;
	char         *north_texture;
	char         *south_texture;
	char         *west_texture;
	char         *east_texture;
	t_color      ceil;
	t_color      floor;
} t_map;

typedef struct s_cub
{
	mlx_t	*mlx;
	t_map	map;
	int		ceil_color;
	int		floor_color;
} t_cub;

typedef	struct s_cube
{
	mlx_t		*mlx;
	mlx_image_t	*img;
	float		move_speed; // player move speed
	int			tile_size; // how big the map would be drawn
	float		pos_x; // player start position in the x axis
	float		pos_y; // player start position in the y axis
	int			map_x; // player start position as int in x axis
	int			map_y; // player start position as int in y axis
	float		dir_x; // which way the player is facing
	float		dir_y; // which way the player is facing for example for the dirX and dirY (-1, 0) mean facing left side
	float		camera_x; // normalize the value between left most ray and right most ray (-1, 1)
	float		plane_x; // define the player field of view (FOV)  in x axis
	float		plane_y; // define the player field of view (FOV) in y axis determining how wide the vision is
	float		ray_dir_x; // direction of the current ray in x axis
	float		ray_dir_y; // direction of the current ray in y axis
	float		delta_dist_x; // distance the ray travels to cross one grid cell in the x direction
	float		delta_dist_y; // distance the ray travels to cross one grid cell in the y direction
	float		side_dist_x; // the current distance from the ray's starting position to the next horizontal grid line
	float		side_dist_y; // the current distance from the ray's starting position to the next vertical grid line
	float		perp_wall_dist; // the distance to walls
	int			step_x; // step to move in x axis 1 move right -1 move left
	int			step_y; // steo to move in y axis 1 move up -1 move down
	float		rot_speed; // rotation speed
	char		**mapp; // the map in 2d array
	int			hit; // variable to stop the raycast loop
	int			side; //  indicates which type of grid line the ray has just crossed (0 vertical grid 1 horizontal grid)
	int			line_height; // the wall height
	int			draw_start; // start position of the vertical line on the screen
	int			draw_end; // end position of the vertical line on the screen
	int			color;
	int			fd;
}	t_cube;

typedef	struct s_dir
{
	char		*dir;
	double		*dir_x;
	double		*dir_y;
	double		*plane_x;
	double		*plane_y;
}	t_dir;

/*
 *
	typedef struct s_mlx
	{
		  void    *window;
		  void    *context;// Abstracted opengl data.
		  int     width;
		  int     height;
		  double  delta_time;// time between the previos frame and the current frame.
	}       mlx_t;
*/

//utils
void    ft_putstr_fd(const char *str, int fd);
size_t	ft_strlen(char *str);
void    ft_exit(const char *msg);
void    ft_error(void);
char	*ft_strdup(char *str);

#endif

