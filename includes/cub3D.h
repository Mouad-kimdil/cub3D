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
# define INVALID_MAP "Error :\n Map must contain Textures\
 and Colors First than map\n"
# define COLOR_ERR "Ceil && floor must have 3 int >= 0 \
&& <= 255 rgb\n"
# define CONT_ERR "Error :\n InValid Map Content expec \
(TEXT ->  CL -> MAP)\n"
# define MAP_ERR "Error :\n Map Not Valid (Texture || Color) Prob\n"

# define HIT_VER 0
# define HIT_HOR 1
# define WIDTH 1200
# define HEIGHT 920

typedef struct s_color
{
    int r;
    int g;
    int b;
} t_color;

typedef struct s_vector
{
	double x;
	double y;
} t_vector;

typedef struct s_vect_int
{
        int x;
        int y;
} t_vect_int;


typedef struct s_raycast
{
    t_vect_int  	map_pos;
	float			camera_x; // normalize the value between left most ray and right most ray (-1, 1)
    t_vector    	ray_dir;
    t_vector    	delta_dist;
    t_vector    	side_dist;
	float			perp_wall_dist; // the distance to walls
    t_vect_int  	step;
	int				hit; // variable to stop the raycast loop
	int				side; //  indicates which type of grid line the ray has just crossed (0 vertical grid 1 horizontal grid)
	int				line_height; // the wall height
	int				draw_start; // start position of the vertical line on the screen
	int				draw_end; // end position of the vertical line on the screen
	int				color;
	long			tx;
	mlx_texture_t	*target_texture;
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


typedef struct s_player
{
	t_vector pos;
	t_vector dir;
	t_vector plan;
	float	move_speed;
	float	rot_speed;
} t_player;


typedef struct s_cub
{
    mlx_t		*mlx;
	mlx_image_t	*img;
	t_textures	textures;
    t_map		map;
	t_player	player;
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
void	check_color(t_cub *cub, char **rgb);
int		color_set(t_cub *cub, t_color *color, char *clean_line);
int		check_colors(t_color *color);
int		only_map_chars(char *str);
int		set_grid(t_map *map);
int		check_rest(t_map *map);
void	comp_read(t_cub *cub, t_map *map);
void	read_map(t_cub *cub);
void	hooks(void *param);
int 	get_rgb(t_color *color);
void 	load_text(t_cub *cub);
void 	clean_text(t_cub *cub);
void    raycast(t_cub *cub);
void	texture_mapping(t_cub *cub, int ray);
void	mapping_prep(t_cub *cub);
void	mapping_prep_help(t_cub *cub, double wx);
void	line_calc(t_cub *cub);
void	dda_perform(t_cub *cub);
void	raycast_calc(t_cub *cub, int ray);
void	prep_dda(t_cub *cub);
void	tex_helper(t_cub *cub, long tex_y, int ray, int y);
int		get_rgb(t_color *color);
int		longest_len(char **map);
char	*normalise_line(char *str, size_t l);
int		count_char(char *str);
int		ft_cond(char **map, int i, int j);
int		in_bounds(t_map *map, int x, int y);
int		is_player(char c);
int		player_check(char **map, int i, int j);
char	**dup_map(t_map *map);
int		check_texture(t_cub *cub);
int		check_map(t_map *map);
void	normalise_map(t_map *map);
int		is_valid_helper(t_map *map);

#endif

