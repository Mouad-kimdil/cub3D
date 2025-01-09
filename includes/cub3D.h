/*                                                        :::      ::::::::   */
/*   cub3D.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shisui <shisui@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 23:02:14 by hel-asli          #+#    #+#             */
/*   Updated: 2024/12/27 06:48:24 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <stdio.h>
# include <stddef.h>
# include <string.h>
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <math.h>
# include <stddef.h>
# include "../MLX42/include/MLX42/MLX42.h"
# include "../includes/get_next_line.h"


# define MSG_ERR "Error : \n expected : ./cub3D <map.cub>\n"
# define EXT_ERR "Error :\n map format must be <*.cup>\n"
# define MALLOC_FAILURE "Error :\n Malloc Failure\n"
# define TEXT_ERR_MSG "Error :\n Expected one Path per Texture\n"
# define OPEN_MSG "Error :\n Can't Open File\n"
# define INVALID_MAP "Error :\n Map must contain Textures and Colors First than map\n"


# define WIDTH 1600
# define HEIGHT 900

typedef struct s_color
{
    int r;
    int g;
    int b;
} t_color;

typedef struct s_raycast
{
    float		move_speed; // player move speed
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
	int			hit; // variable to stop the raycast loop
	int			side; //  indicates which type of grid line the ray has just crossed (0 vertical grid 1 horizontal grid)
	int			line_height; // the wall height
	int			draw_start; // start position of the vertical line on the screen
	int			draw_end; // end position of the vertical line on the screen
	int			color;
}	t_raycast;

typedef	struct s_dir
{
	char		*dir;
	double		*dir_x;
	double		*dir_y;
	double		*plane_x;
	double		*plane_y;
}	t_dir;

typedef struct s_map
{
    int         fd;
    char        **map;
    char        **dup;
    char        *line;
    char         *ids[8];
    char         *north_texture;
    char         *south_texture;
    char         *west_texture;
    char         *east_texture;
    t_color      ceil;
    t_color      floor;
}	t_map;

typedef struct s_texture
{
	char			*path;
	mlx_texture_t	*png_texture;
} t_texture;


typedef struct s_textures
{
	t_texture north;
	t_texture south;
	t_texture west;
	t_texture east;
} t_textures;


typedef struct s_cub
{
    mlx_t		*mlx;
	mlx_image_t	*img;
	t_textures	textures;
    t_map		map;
	t_raycast	raycast;
	t_dir		direction;
    uint32_t	ceil_color;
    uint32_t	floor_color;
} t_cub;


//utils
void    ft_putstr_fd(const char *str, int fd);
int     ft_strlen(char *str);
void    ft_exit(const char *msg, t_cub *cub, int flag);
void    ft_error(t_cub *cub, int flag);
int     ft_strcmp(const char *s1, const char *s2);
int     starts_with(char *line, char *str);
char    **ft_split(char const *s);
int     ft_strncmp(const char *s1, const char *s2, size_t n);
int     ft_is_space(char c);
int     arr_len(char **arr);
char	**ft_splitv2(char const *s, char c);
char	*ft_strrchr(char *s, int c);
void    clean_cub(t_cub *cub);
char    **add_arr(char **arr, char *str);
int     str_include(char *str, char c);
void    print_cub(t_cub *cub);
void    *ft_memset(void *str, int c, size_t n);
void    free_line(char  **line);

//parsing
int     check_extension(char *file, char *end);
void    basic_parse(t_cub *cub, int ac, char **av);
void    arr_free(char **str);
char    *rm_new_line(t_cub * cub, char *str);
int     empty_line(char *line);
int     only_one(char *str);
int     only_digit(char *str);
void    init_info(char *info[7]);
int     check_line(t_cub *cub, t_map *map, char *line);
int     set_info(char **key, char *line, t_cub * cub, int f);
void    set_info_helper(char *value, t_cub *cub, char *key);
int     color_set(t_cub *cub, t_color *color, char *clean_line);
void    parse_map_content(t_cub *cub);
int     is_valid_map(t_map *map);
int		check_rgb(char *str);
int		big_num(char *num);
void	img_prepare(t_cub *cub); 
void	check_color(t_cub *cub, char **rgb);
int		color_set(t_cub *cub, t_color *color, char *clean_line);
int		check_colors(t_color *color);
int		only_map_chars(char *str);
int		set_grid(t_map *map);
int		check_rest(t_map *map);
void	comp_read(t_cub *cub, t_map *map);
void	read_map(t_cub *cub);

#endif

