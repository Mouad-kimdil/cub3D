/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/25 10:57:47 by hel-asli          #+#    #+#             */
/*   Updated: 2025/03/02 00:47:04 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H

# include "../MLX42/include/MLX42/MLX42.h"
# include "get_next_line.h"
# include <fcntl.h>
# include <math.h>
# include <pthread.h>
# include <stddef.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

# define INV_TEXTURE_COLOR "Map :Not Valid (Texture || Color) Pro\n"
# define INV_CHAR "Error :\n InValid Char In Map\n"
# define INV_CON "Error :\n InValid Map Content expec (TEXT ->  CL -> MAP)\n"
# define MSG_ERR "Error : \n expected : ./cub3D <map.cub>\n"
# define EXT_ERR "Error :\n map format must be <*.cup>\n"
# define MALLOC_FAILURE "Error :\n Malloc Failure\n"
# define TEXT_ERR_MSG "Error :\n Expected one Path per Texture\n"
# define OPEN_MSG "Error :\n Can't Open File\n"
# define INVALID_MAP "Error : \
			Map must contain Textures and Colors First than map\n"

# define WIDTH 1200
# define HEIGHT 900

# define HIT_HOR 1
# define HIT_VER 0

# define FRAME_DURATION 0.05

# define GREEN 0x00FF00B6
# define BLACK 0x000000FF
# define WHITE 0xFFFFFFFF
# define BROWN 0x8B4513FF
# define BLUE 0x6495EDFF
# define GRAY 0x999999FF

typedef enum e_game_state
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
	int	r;
	int	g;
	int	b;
}	t_color;

typedef struct s_vector
{
	double	x;
	double	y;
}	t_vector;

typedef struct s_vect_int
{
	int	x;
	int	y;
}	t_vect_int;

typedef struct s_colors
{
	uint8_t	*pixel;
	uint8_t	red;
	uint8_t	green;
	uint8_t	blue;
	uint8_t	alpha;
}	t_colors;

typedef struct s_raycast
{
	t_vect_int		map_pos;
	float			camera_x;
	t_vector		ray_dir;
	t_vector		delta_dist;
	t_vector		side_dist;
	float			perp_wall_dist;
	t_vect_int		step;
	int				hit;
	int				side;
	int				line_height;
	int				draw_start;
	int				draw_end;
	uint32_t		color;
	mlx_texture_t	*texture;
	double			wall_x;
	long			tx;
	double			offset;
	double			tex_pos;
	double			zbuffer[WIDTH];
}	t_raycast;

typedef struct s_dir
{
	char	*dir;
	double	*dir_x;
	double	*dir_y;
	double	*plane_x;
	double	*plane_y;
}	t_dir;

typedef struct s_ray
{
	float		camera_x;
	t_vector	ray_dir;
	t_vector	delta_dist;
	t_vect_int	map_pos;
	t_vect_int	step;
	t_vector	side_dist;
	int			hit;
	int			side;
	float		perp_wall_dist;
}	t_ray;

typedef struct s_sprite
{
	char			*path;
	double			x;
	double			y;
	t_vect_int		pos;
	double			distance;
	mlx_texture_t	*text;
	int				health;
	int				check;
	int				hit;
	int				num;
}	t_sprite;

typedef struct s_map
{
	int		fd;
	char	**map;
	char	**dup;
	char	*line;
	char	*ids[7];
	int		height;
	int		width;
	char	*north_texture;
	char	*south_texture;
	char	*west_texture;
	char	*east_texture;
	char	*ceil_texture;
	char	*floor_texture;
}	t_map;

typedef struct s_texture
{
	char			*path;
	mlx_texture_t	*png_texture;
}	t_texture;

typedef struct s_textures
{
	t_texture	north;
	t_texture	south;
	t_texture	west;
	t_texture	east;
	t_texture	ceil;
	t_texture	floor;
}	t_textures;

typedef struct s_player
{
	t_vector	pos;
	t_vector	dir;
	t_vector	plan;
	float		move_speed;
	float		rot_speed;
}	t_player;

typedef enum e_door_state
{
	OPEN,
	CLOSE,
	OPENING,
	CLOSING,
}	t_door_state;

typedef enum e_door_type
{
	SLIDE_UP,
	HIDDEN,
	SPRITE,
}	t_door_type;

typedef struct s_door_ray
{
	float				prep_dist;
	int					side;
	t_vector			ray_dir;
	int					ray;
	struct s_door_ray	*next;
}	t_door_ray;

typedef struct s_doors
{
	t_vect_int		pos;
	t_door_ray		*ray;
	t_door_type		type;
	float			distance;
	int				f;
	float			height;
	int				s;
	float			prev_pr;
	mlx_texture_t	*door;
	t_door_state	state;
	t_sprite		sprite;
	struct s_doors	*next;
}	t_doors;

typedef struct s_minimap
{
	float			radius;
	mlx_image_t		*img;
	int				tile_size;
	int				radar_radius;
	t_vector		center;
	t_vector		offset;
}	t_minimap;

typedef struct s_texture_elem
{
	int			tex_x;
	int			d;
	int			tex_y;
	uint32_t	color;
	t_colors	colors;
}	t_texture_elem;

typedef struct s_reload
{
	char				*path[79];
	mlx_texture_t		*tex;
	mlx_texture_t		*frames[79];
	int					current_frame;
	int					num_of_frames;
	int					check;
	int					reload;
	t_texture_elem		elem;
}	t_reload;

typedef struct s_weapon
{
	char				*path[79];
	mlx_texture_t		*tex;
	mlx_texture_t		*frames[79];
	int					current_frame;
	double				frame_timer;
	int					num_of_frames;
	t_texture_elem		elem;
}	t_weapon;

typedef struct s_shot
{
	int					check;
	char				*path[37];
	mlx_texture_t		*tex;
	mlx_texture_t		*frames[37];
	int					current_frame;
	int					num_of_frames;
	t_texture_elem		elem;
}	t_shot;

typedef struct s_hands
{
	int					tr;
	char				*path;
	mlx_texture_t		*tex;
	t_texture_elem		elem;
}	t_hands;

typedef struct s_move
{
	int					tr;
	char				*path[21];
	mlx_texture_t		*tex;
	mlx_texture_t		*frames[21];
	int					current_frame;
	int					num_of_frames;
	t_texture_elem		elem;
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
	t_texture_elem		elem;
}	t_vars;

typedef struct s_game
{
	pthread_t			thread;
	char				*path;
	mlx_texture_t		*tex;
	pthread_mutex_t		load_mutex;
	int					loading_complete;
	t_texture_elem		elem;
}	t_game;

typedef struct s_tex_door
{
	int				y;
	int				line_height;
	int				draw_start;
	int				draw_end;
	double			wx;
	mlx_texture_t	*t;
	double			step;
	double			tex_pos;
	long			tx;
	long			tex_y;
	uint8_t			*pixel;
}	t_tex_door;

typedef struct s_cub
{
	mlx_t			*mlx;
	mlx_image_t		*img;
	t_textures		textures;
	t_minimap		minimap;
	t_map			map;
	t_doors			*doors;
	int32_t			wd;
	int32_t			ht;
	char			*doors_path[6];
	char			*sprite_path[14];
	char			*hidden_door_path[3];
	mlx_texture_t	*open_hidden_png;
	mlx_texture_t	*close_hidden_png;
	t_player		player;
	t_raycast		raycast;
	t_dir			direction;
	t_vars			vars;
	t_hands			hands[2];
	t_weapon		weapon[2];
	t_move			move[2];
	t_shot			shot[2];
	t_reload		reload;
	t_game			game;
	t_ray			ray;
	int				sp;
	int				val;
	int				check;
	int				tr;
	int				num;
	int				animation;
}	t_cub;

void			ft_exit(const char *msg, t_cub *cub, int flag);
void			ft_error(t_cub *cub, int flag);
void			err_exit(char *str);
void			clean_cub(t_cub *cub);
void			free_line(char **line);
void			free_arr(void **arr);
void			free_line(char **line);
void			ft_free(void **ptr);
void			string_free(char **str);
void			exit_invalid_config(t_cub *cub);
void			cleanup(t_cub *cub);
void			clean_move(t_cub *cub);
void			clean_weapons(t_cub *cub);
void			clean_shot(t_cub *cub);
void			clean_reload(t_cub *cub);
void			clean_game(t_cub *cub);
void			clean_sprites(t_cub *cub);
void			clean_doors(t_cub *cub);
void			clean_path(t_cub *cub);
void			clean_texture(t_cub *cub);
void			clean_directions(t_cub *cub);

int				ft_strlen(char *str);
int				ft_strcmp(const char *s1, const char *s2);
void			ft_putstr_fd(const char *str, int fd);
char			**ft_split(char const *s);
int				ft_strncmp(const char *s1, const char *s2, size_t n);
int				arr_len(char **arr);
int				ft_is_space(char c);
int				starts_with(char *line, char *str);
char			**ft_splitv2(char const *s, char c);
char			*ft_strrchr(char *s, int c);
char			**add_arr(char **arr, char *str);
int				str_include(char *str, char c);
void			*ft_memset(void *str, int c, size_t n);

void			generate_sprite_paths(t_cub *cub, char *path, int count);
void			generate_shot_paths(t_cub *cub, char *path, int count, int j);
void			generate_reload_paths(t_cub *cub, char *path, int count);
void			gen_weapon_paths(t_cub *cub, char *path, int count, int j);
void			gen_move_paths(t_cub *cub, char *path, int count, int j);
void			initialize_weapon_sprites(t_cub *cub);
void			initialize_action_sprites(t_cub *cub);
void			initialize_move_sprites(t_cub *cub);
void			initialize_sprites(t_cub *cub);
void			set_doors_path(t_cub *cub);

void			load_textures(t_cub *cub);
void			load_background(t_cub *cub);
void			load_essential(t_cub *cub);
void			load_door(t_cub *cub, int i, int j);
void			load_hidden_door(t_cub *cub, int i, int j);
void			load_enemie(t_cub *cub, int i, int j, int *num);
void			load_weapon(t_cub *cub, int i);
void			load_move(t_cub *cub, int i);
void			load_reload(t_cub *cub);
void			load_shot(t_cub *cub);

void			update_reload(t_cub *cub, int *x);
void			update_shot(t_cub *cub, int *x);
void			update_move(t_cub *cub, int *x);
void			update_weapon(t_cub *cub, int *x);

void			*routine(void *arg);
void			build_doors(t_cub *cub);

int				get_random_value(void);
int				get_rgb(t_color *color);

double			*set_val(double x1, double x2, double x3, double x4);
void			find_player(t_cub *cub);
void			set_player_dir(t_cub *cub, char dir, int x, int y);
void			set_direction(t_cub *cub);

void			put_weapon_pixel(t_cub *cub, int x, int y);
void			put_hands_pixel(t_cub *cub, int x, int y);
void			put_shot_pixel(t_cub *cub, int x, int y);
void			put_reload_pixel(t_cub *cub, int x, int y);
void			put_move_pixel(t_cub *cub, int x, int y);
void			draw_crosshair(t_cub *cub);

void			compute_sprite_transform(t_cub *cub, t_sprite *sprite);
void			clamp_sprite_dimensions(t_cub *cub, t_sprite *sprite,
					int *stripe);
void			put_sprite_pixel(t_cub *cub, t_sprite *sprite,
					int stripe, int y);

void			calculate_sprite_tex_y(t_cub *cub, t_sprite *sprite, int y);
int				is_valid_pixel(t_cub *cub, t_sprite *sprite);
void			calculate_sprite_tex_y(t_cub *cub, t_sprite *sprite, int y);

float			calculate_distance(t_cub *cub);
void			pre_wall_tex(t_cub *cub);
void			walls_tex(t_cub *cub, int ray);
void			add_door_ray(t_cub *cub, int ray);
void			move_dda(t_cub *cub);
void			calc_sprite(t_cub *cub);

int				check_extension(char *file, char *end);
void			basic_parse(t_cub *cub, int ac, char **av);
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
void			check_color(t_cub *cub, char **rgb);
int				color_set(t_cub *cub, t_color *color, char *clean_line);
int				check_colors(t_color *color);
int				only_map_chars(char *str);
int				set_grid(t_map *map);
int				check_rest(t_map *map);
void			comp_read(t_cub *cub, t_map *map);
void			read_map(t_cub *cub);
int				in_bounds(t_map *map, int x, int y);
int				ft_cond(char **map, int i, int j);
int				is_player(char c);
int				is_player_way(char c);
int				door_cond(char **map, int i, int j);
void			flood_fill_recursive(t_map *map, int x, int y);
void			normalise_map(t_map *map);
char			*normalise_line(char *str, size_t l);
int				longest_len(char **map);
int				check_map(t_map *map);
int				count_char(char *str);
int				check_boundries(char *line);
int				check_texture(t_map *map);
int				space_count(char *str);
int				player_check(char **map, int i, int j);
int				is_valid_helper(t_map *map);
void			build_check_map(t_map *map);
char			**dup_map(t_map *map);

void			raycast_calc(t_cub *cub, int ray);
void			dda_perform(t_cub *cub, int ray);
void			raycast(t_cub *cub);
void			cast_ray(t_cub *cub);
int				get_num(t_doors *door);
void			reduce_health(t_cub *cub, int num);

void			rotate(t_cub *cub, double rot_speed);
void			handle_mouse(t_cub *cub);
void			move_player_up_down(t_cub *cub, int dir);
void			move_left_and_right(t_cub *cub, int dir);
void			hooks(void *param);

mlx_texture_t	*chose_texture(t_cub *cub);
void			ceil_floor_text(t_cub *cub, int ray, int f);
void			ceil_texture(t_cub *cub, int ray, int y);
void			floor_texture(t_cub *cub, int ray, int y);
void			door_keys(t_cub *cub);
void			move_keys(t_cub *cub);
void			rotate_keys(t_cub *cub);
void			load_page(t_cub *cub);
void			loading_screen(t_cub *cub);
void			weapon_keys(t_cub *cub);
void			cursor_mode(t_cub *cub);

size_t			lst_size(t_doors *door);
t_doors			*lst_new_door(t_door_ray *ray, int x, int y, t_door_type type);
t_doors			*lst_add_door(t_doors **door, t_doors *new);
void			doors_clear(t_doors *doors);
t_door_ray		*lst_new_ray(float pre, int side, int ray);
t_door_ray		*lst_add_ray(t_door_ray **rays, t_door_ray *ray);
void			rays_clear(t_doors *doors);
t_doors			*get_last_door(t_doors *doors);
uint32_t		get_color_fog(uint8_t *pixel, float distance);

void			dda_prep(t_cub *cub);
void			render_sprites(t_cub *cub, t_sprite *sprite);
void			render_move(t_cub *cub);
void			render_hands(t_cub *cub);
void			render_weapon(t_cub *cub);
char			*ft_itoa(int nb);
int				ft_len(long nb);
char			*ft_strjoin_v2(char *s1, char *s2);

void			reduce_health(t_cub *cub, int num);
int				get_num(t_doors *door);
void			cast_ray(t_cub *cub);

void			clean_text(t_cub *cub);
void			render_shot(t_cub *cub);
void			cast_ray(t_cub *cub);
void			reload_weapon(t_cub *cub);

void			draw_minimap(t_cub *cub);
void			door_animation(t_doors *door, t_cub *cub);
t_doors			*target_door(t_doors *doors);
void			update_door(t_cub *cub);
void			draw_tile_helper(t_cub *cub, t_vect_int pixel,
					uint32_t color);
void			tile_helper(t_cub *cub, int x, int y);
void			draw_circle_border(t_cub *cub, uint32_t color);
void			draw_tile(t_cub *cub, float x, float y, uint32_t color);
t_doors			*find_max(t_doors *doors);
void			swap_helper(t_doors *temp, t_doors *tmp);
void			sort_doors(t_doors *doors);
int				in_fov(t_doors *doors);
void			door_text(t_cub *cub, t_door_ray *ray, t_doors *door);
void			door_t(t_cub *cub, t_door_ray *ray, t_doors *door);
void			cast_ray_pre(t_cub *cub);
void			cast_ray_calc(t_cub *cub);
bool			is_not_sprite(char c);
void			pre_calc(t_cub *cub, t_door_ray *ray,
					t_tex_door *tex, t_doors *door);

#endif
