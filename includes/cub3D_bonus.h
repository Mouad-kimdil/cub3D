/*                                                        :::      ::::::::   */
/*   cub3D.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shisui <shisui@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 23:02:14 by hel-asli          #+#    #+#             */
/*   Updated: 2024/12/27 06:48:24 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H

# include <stdio.h>
# include <pthread.h>
# include <stddef.h>
# include <string.h>
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <math.h>
# include <stddef.h>
# include "get_next_line.h"
# include "../MLX42/include/MLX42/MLX42.h"


# define MSG_ERR "Error : \n expected : ./cub3D <map.cub>\n"
# define EXT_ERR "Error :\n map format must be <*.cup>\n"
# define MALLOC_FAILURE "Error :\n Malloc Failure\n"
# define TEXT_ERR_MSG "Error :\n Expected one Path per Texture\n"
# define OPEN_MSG "Error :\n Can't Open File\n"
# define INVALID_MAP "Error :\n Map must contain Textures and Colors First than map\n"


# define WIDTH 1200
# define HEIGHT 920

# define HIT_HOR 1
# define HIT_VER 0

# define FRAME_DURATION 0.05

# define GREEN 0x00FF00B6
# define BLACK 0x000000FF
# define WHITE 0xFFFFFFFF
# define BROWN 0x8B4513FF
# define BLUE 0x6495EDFF
# define GRAY 0x999999FF

typedef	enum e_game_state
{
	STATE_LOADING,
	STATE_RUNNING,
}	t_game_state;

typedef enum e_mouse_state
{
	IN,
	OUT,
}	t_mouse_state;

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

typedef struct s_colors
{
	uint8_t	*pixel;
	uint8_t	red;
	uint8_t	green;
	uint8_t	blue;
	uint8_t	alpha;
}	t_colors;

typedef	struct s_ray
{
	double		camera_x;
	t_vector	ray_dir;
	t_vector	delta_dist;
	t_vect_int	map_pos;
	t_vect_int	step;
    t_vector    side_dist;
	int			hit;
	int			side;
	double		perp_wall_dist;
	int			check;
	int			health;
}	t_ray;

typedef struct s_raycast
{
    t_vect_int  map_pos;
	double		camera_x; // normalize the value between left most ray and right most ray (-1, 1)
    t_vector    ray_dir;
    t_vector    delta_dist;
    t_vector    side_dist;
	double		perp_wall_dist; // the distance to walls
    t_vect_int  step;
	int			hit; // variable to stop the raycast loop
	int			side; //  indicates which type of grid line the ray has just crossed (0 vertical grid 1 horizontal grid)
	int			line_height; // the wall height
	int			draw_start; // start position of the vertical line on the screen
	int			draw_end; // end position of the vertical line on the screen
	uint32_t	color;
	mlx_texture_t *texture; // selected texture for wall (NO || SO || WE || EA) 
	double		wall_x; // where exacly the wall was hit .
	long		tx;
	double		offset;
	double		tex_pos;
	double		zBuffer[WIDTH];
}	t_raycast;

typedef	struct s_dir
{
	char		*dir;
	double		*dir_x;
	double		*dir_y;
	double		*plane_x;
	double		*plane_y;
}	t_dir;

typedef struct s_sprite
{
	char			*path;
	double			x;
	double			y;
	double			distance;
	mlx_texture_t	*text;
}	t_sprite;

typedef struct s_map
{
    int         fd;
    char        **map;
    char        **dup;
    char        *line;
    char         *ids[7];
	int			height;
	int			width;
    char         *north_texture;
    char         *south_texture;
    char         *west_texture;
    char         *east_texture;
	char		 *ceil_texture;
	char		 *floor_texture;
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
	t_texture ceil;
	t_texture floor;
} t_textures;


typedef struct s_player
{
	t_vector pos;
	t_vector dir;
	t_vector plan;
	double	move_speed;
	double	rot_speed;
} t_player;


typedef enum e_door_state
{
	OPEN,
	CLOSE, 
	OPENING,
	CLOSING,
} t_door_state;

typedef enum e_door_type
{
	SLIDE_UP,
	HIDDEN,
	SPRITE,
} t_door_type;

typedef struct s_door_ray
{
	double				prep_dist;
	int					side;
	t_vector			ray_dir;
	int 				ray;
	struct s_door_ray	*next;
} t_door_ray;


typedef struct s_doors
{
	t_vect_int		pos;
	t_door_ray		*ray;
	t_door_type		type;
	double			distance;
	int				f;
	double			height;
	double			prev_pr;
	mlx_texture_t	*door;
	t_door_state	state;
	t_sprite		sprite;
	struct s_doors	*next;
} t_doors;

typedef struct s_minimap
{
	double		radius;
	int			tile_size;
	int			radar_radius;
	t_vector	center;
	t_vector	offset;
} t_minimap;

typedef struct s_texture_element
{
	int				tex_x;
	int				d;
	int				tex_y;
	uint32_t		color;
	t_colors		colors;
}	t_texture_element;

typedef struct s_reload
{
	char            	*path[79];
	mlx_texture_t		*tex;
	mlx_texture_t   	*frames[79];
    int             	current_frame;
	int					num_of_frames;
	int					check;
	int					reload;
	t_texture_element	element;
}	t_reload;

typedef struct s_weapon
{
	char            	*path[79];
	mlx_texture_t		*tex;
	mlx_texture_t   	*frames[79];
    int             	current_frame;
	double				frame_timer;
	int					num_of_frames;
	t_texture_element	element;
}	t_weapon;

typedef struct s_shot
{
	int					check;
	char				*path[37];
	mlx_texture_t		*tex;
	mlx_texture_t		*frames[37];
	int					current_frame;
	int					num_of_frames;
	t_texture_element	element;
}	t_shot;

typedef struct s_hands
{
	int					tr;
	char            	*path;
	mlx_texture_t		*tex;
	t_texture_element	element;
}	t_hands;

typedef	struct s_move
{
	int					tr;
	char				*path[21];
	mlx_texture_t		*tex;
	mlx_texture_t		*frames[21];
	int					current_frame;
	int					num_of_frames;
	t_texture_element	element;
}	t_move;

typedef struct s_vars
{
	double				sprite_x;
	double				sprite_y;
	double				inv_matrix;
	double				transform_x;
	double				transform_y;
	int					sprite_screen_x;
	int					sprite_height;
	int					draw_start_y;
	int					draw_end_y;
	int					sprite_width;
	int					draw_start_x;
	int					draw_end_x;
	t_texture_element	element;
}	t_vars;

typedef	struct s_game
{
	pthread_t			thread;
	char				*path;
	mlx_texture_t		*tex;
	pthread_mutex_t		load_mutex;
	int					loading_complete;
	t_texture_element	element;
}	t_game;

typedef struct s_cub
{
	mlx_t			*mlx;
	mlx_image_t		*img;
	mlx_image_t		*minimap;
	t_textures		textures;
	t_minimap 		mmap;
	t_map			map;
	t_doors			*doors;
	char			*doors_path[6];
	char			*hidden_door_path[3];
	mlx_texture_t	*open_hidden_png;
	mlx_texture_t	*close_hidden_png;
	t_player		player;
	t_raycast		raycast;
	t_dir			direction;
	t_sprite		sprite;
	t_vars			vars;
	t_hands			hands[3];
	t_weapon		weapon[3];
	t_move			move[3];
	t_shot			shot[2];
	t_reload		reload;
	t_game			game;
	t_ray			ray;
	int				sp;
	int				val;
	int				check;
} t_cub;

//utils

void			ft_putstr_fd(const char *str, int fd);
int				ft_strlen(char *str);
void			ft_exit(const char *msg, t_cub *cub, int flag);
void			ft_error(t_cub *cub, int flag);
int				ft_strcmp(const char *s1, const char *s2);
int				starts_with(char *line, char *str);
char			**ft_split(char const *s);
int				ft_strncmp(const char *s1, const char *s2, size_t n);
int				ft_is_space(char c);
int				arr_len(char **arr);
char			**ft_splitv2(char const *s, char c);
char			*ft_strrchr(char *s, int c);
void			clean_cub(t_cub *cub);
char			**add_arr(char **arr, char *str);
int				str_include(char *str, char c);
void			*ft_memset(void *str, int c, size_t n);
void			free_line(char **line);

// parsing
int				check_extension(char *file, char *end);
void			basic_parse(t_cub *cub, int ac, char **av);
void			arr_free(char **str);
char			*rm_new_line(t_cub *cub, char *str);
int				empty_line(char *line);
int				only_one(char *str);
int				only_digit(char *str);
void			init_info(char *info[7]);
int				check_line(t_cub *cub, t_map *map, char *line);
int				set_info(char **key, char *line, t_cub *cub);
void			set_info_helper(char *value, t_cub *cub, char *key);
void			parse_map_content(t_cub *cub);
int				is_valid_map(t_map *map);
void			img_prepare(t_cub *cub);
void			check_color(t_cub *cub, char **rgb);
int				color_set(t_cub *cub, t_color *color, char *clean_line);
int				check_colors(t_color *color);
int				only_map_chars(char *str);
int				set_grid(t_map *map);
int				check_rest(t_map *map);
void			comp_read(t_cub *cub, t_map *map);
void			read_map(t_cub *cub);

// raycast
void			raycast_calc(t_cub *cub, int ray);
void			dda_perform(t_cub *cub, int ray);
void			walls_text(t_cub *cub, int ray);
void			raycast(t_cub *cub);

// hooks

void			rotate(t_cub *cub, double rot_speed);
void			handle_mouse(t_cub *cub);
void			move_player_up_down(t_cub *cub, int dir);
void			move_left_and_right(t_cub *cub, int dir);
void			hooks(void *param);

// texture
mlx_texture_t	*chose_texture(t_cub *cub);
void			ceil_floor_text(t_cub *cub, int ray, int f);

size_t			lst_size(t_doors *door);
t_doors			*lst_new_door(t_door_ray *ray, int x, int y, t_door_type type);
t_doors			*lst_add_door(t_doors **door, t_doors *new);
void			doors_clear(t_doors *doors);
t_door_ray		*lst_new_ray(double pre, int side, int ray);
t_door_ray		*lst_add_ray(t_door_ray **rays, t_door_ray *ray);
void			rays_clear(t_doors *doors);
t_doors			*get_last_door(t_doors *doors);
uint32_t		get_color_fog(uint8_t *pixel, double distance);

void			dda_prep(t_cub *cub);
void			init_sprite_v1(t_cub *cub);
void			init_path_v1(t_cub *cub, char *path, int count, int j);
void			init_sptite_v2(t_cub *cub);
void			init_path_v2(t_cub *cub, char *path, int count, int j);
void			render_sprites(t_cub *cub, t_sprite sprite);
void			render_move(t_cub *cub);
void			update_move_animation(t_cub *cub);
void			render_hands(t_cub *cub);
void			render_weapon(t_cub *cub);
void			update_sprite_animation_v3(t_cub *cub, double delta_time);
void			draw_crosshair(t_cub *cub);
char			*ft_itoa(int nb);
int				ft_len(long nb);
char			*ft_strjoin_v2(char *s1, char *s2);

void			init_sprite_v3(t_cub *cub);
void			init_path_v3(t_cub *cub, char *path, int count, int j);
void			ft_free(void **ptr);
void			clean_text(t_cub *cub);
void			free_line(char **line);
void			free_arr(void **arr);
void			render_shot(t_cub *cub);
void			reload_weapon(t_cub *cub);

#endif
