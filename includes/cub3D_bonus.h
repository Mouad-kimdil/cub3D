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

# define WIDTH 800
# define HEIGHT 500

# define HIT_HOR 1
# define HIT_VER 0

# define FRAME_DURATION 0.05
# define ANIM_FRAME 0.03
# define DOOR_OPEN_HEIGHT 0.03
# define DOOR_SPEED 2.0
# define NUM_LOADERS 4
# define ENEMY_TEXTURES 13
# define ENEMY_TEX_H 512
# define TEXT_LEN 48
# define STAGE_COUNT 5

# define MOVE_SPEED 3.5
# define ROT_SPEED 2.5
# define MOUSE_SENS 0.003
# define WALL_MARGIN 0.2

# define MAX_HP 100
# define MAG_SIZE 12
# define START_AMMO 36
# define HEAL_AMOUNT 25
# define AMMO_PICKUP 12
# define KNIFE_RANGE 1.6
# define KNIFE_DAMAGE 2
# define PISTOL_DAMAGE 1
# define HURT_TIME 0.35
# define MSG_TIME 1.5

# define ENEMY_HP 5
# define ENEMY_SPEED 1.4
# define ENEMY_SIGHT 9.0
# define ENEMY_REACH 1.0
# define ENEMY_DAMAGE 8
# define ENEMY_COOLDOWN 1.2
# define DEATH_TIME 0.7
# define ENEMY_WINDUP 0.35
# define FLASH_TIME 0.07
# define MINIMAP_SIGHT 13.0
# define SECRET_SHADE 218

# define KNIFE_SWING 1
# define KNIFE_HOLD 2
# define KNIFE_RECOVER 3
# define COMBO_TIME 0.45
# define KNIFE_HOLD_TIME 0.08
# define KNIFE_RISE_FIRST 14
# define KNIFE_RISE_LAST 20

# define LB_X0 0.256
# define LB_X1 0.744
# define LB_Y0 0.545
# define LB_Y1 0.638

# define GREEN 0x00FF00B6
# define BLACK 0x000000FF
# define WHITE 0xFFFFFFFF
# define BROWN 0x8B4513FF
# define BLUE 0x6495EDFF
# define GRAY 0x999999FF


typedef enum e_game_state
{
	STATE_LOADING,
	STATE_READY,
	STATE_RUNNING,
	STATE_DEAD,
	STATE_WON,
	STATE_PAUSED,
}	t_game_state;

typedef enum e_enemy_state
{
	ALIVE,
	DYING,
	DEAD,
}	t_enemy_state;

typedef enum e_draw_kind
{
	DRAW_DOOR,
	DRAW_ENEMY,
	DRAW_PICKUP,
}	t_draw_kind;

typedef enum e_enemy_kind
{
	KIND_NORMAL,
	KIND_FAST,
	KIND_TANK,
}	t_enemy_kind;

typedef enum e_pickup_type
{
	PICK_HEALTH,
	PICK_AMMO,
}	t_pickup_type;

typedef enum e_text_id
{
	T_TITLE,
	T_SUB,
	T_HP,
	T_AMMO,
	T_KILLS,
	T_MSG,
	T_STATS1,
	T_STATS2,
	T_COUNT,
}	t_text_id;

typedef enum e_sound
{
	SND_SHOT,
	SND_KNIFE,
	SND_EMPTY,
	SND_RELOAD,
	SND_HIT,
	SND_ENEMY_DIE,
	SND_WINDUP,
	SND_ALERT,
	SND_HURT,
	SND_DOOR,
	SND_PICK_HEALTH,
	SND_PICK_AMMO,
	SND_SECRET,
	SND_CLEAR,
	SND_DEATH,
	SND_COUNT,
}	t_sound;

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

typedef struct s_rect
{
	int	x;
	int	y;
	int	w;
	int	h;
}	t_rect;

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
	t_vector		pos;
	t_vector		spawn;
	mlx_texture_t	*text;
	int				health;
	int				max_hp;
	int				num;
	int				state;
	int				kind;
	int				alert;
	int				moving;
	int				visible;
	int				damage;
	double			speed;
	double			cooldown;
	double			scale;
	double			hit_timer;
	double			death_timer;
	double			attack_cd;
	double			windup;
	double			bob;
}	t_sprite;

typedef struct s_pickup
{
	t_vector	pos;
	int			type;
	int			active;
	double		bob;
}	t_pickup;

typedef struct s_bill
{
	t_vector		pos;
	mlx_texture_t	*tex;
	double			scale;
	double			lift;
	double			sink;
	double			depth;
	int				bright;
	int				shade;
	int				red;
	int				white;
	int				screen_x;
	int				size;
	int				width;
	int				left;
	int				top;
	int				floor_y;
}	t_bill;

typedef struct s_draw
{
	int		kind;
	void	*ptr;
	double	dist;
}	t_draw;

typedef struct s_text
{
	mlx_image_t	*img;
	char		buf[TEXT_LEN];
	int			x;
	int			y;
	int			scale;
	int			align;
	uint32_t	color;
}	t_text;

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

typedef struct s_door_ray
{
	float		prep_dist;
	int			side;
	t_vector	ray_dir;
	int			ray;
}	t_door_ray;

typedef struct s_doors
{
	t_vect_int		pos;
	t_door_ray		*rays;
	int				nrays;
	t_door_type		type;
	float			distance;
	float			height;
	mlx_texture_t	*door;
	t_door_state	state;
	int				found;
	t_sprite		sprite;
	struct s_doors	*next;
}	t_doors;

typedef struct s_minimap
{
	float		radius;
	mlx_image_t	*img;
	int			tile_size;
	int			radar_radius;
	t_vector	center;
	t_vector	offset;
}	t_minimap;

typedef struct s_reload
{
	char			*path[79];
	mlx_texture_t	*frames[79];
	int				current_frame;
	int				num_of_frames;
	double			timer;
	int				check;
	int				reload;
}	t_reload;

typedef struct s_weapon
{
	char			*path[79];
	mlx_texture_t	*frames[79];
	int				current_frame;
	double			frame_timer;
	int				num_of_frames;
}	t_weapon;

typedef struct s_shot
{
	int				check;
	int				impact;
	char			*path[37];
	mlx_texture_t	*frames[37];
	int				current_frame;
	int				num_of_frames;
	double			timer;
}	t_shot;

typedef struct s_hands
{
	int				tr;
	char			*path;
	mlx_texture_t	*tex;
}	t_hands;

typedef struct s_move
{
	int				tr;
	char			*path[21];
	mlx_texture_t	*frames[21];
	int				current_frame;
	int				num_of_frames;
	double			timer;
}	t_move;

typedef struct s_loader
{
	struct s_cub	*cub;
	int				id;
}	t_loader;

typedef struct s_game
{
	pthread_t		threads[NUM_LOADERS];
	t_loader		loaders[NUM_LOADERS];
	int				started;
	int				loaded;
	int				done;
	int				total;
	char			*path;
	mlx_texture_t	*tex;
	pthread_mutex_t	load_mutex;
	int				loading_complete;
}	t_game;

typedef struct s_tex_door
{
	int				y;
	int				line_height;
	int				draw_start;
	int				draw_end;
	double			top;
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
	char			*map_path;
	int				stage;
	t_doors			*doors;
	int32_t			wd;
	int32_t			ht;
	char			*doors_path[6];
	char			*sprite_path[14];
	char			*hidden_door_path[3];
	mlx_texture_t	*open_hidden_png;
	mlx_texture_t	*close_hidden_png;
	mlx_texture_t	*enemy_tex[ENEMY_TEXTURES];
	mlx_texture_t	*pickup_tex[2];
	mlx_texture_t	*weapon_tex;
	t_player		player;
	t_player		spawn;
	t_raycast		raycast;
	t_dir			direction;
	t_hands			hands[2];
	t_weapon		weapon[2];
	t_move			move[2];
	t_shot			shot[2];
	t_reload		reload;
	t_game			game;
	t_ray			ray;
	t_text			texts[T_COUNT];
	t_draw			*draw;
	int				ndraw;
	t_pickup		*pickups;
	int				*row_len;
	int				rows;
	float			row_dist[HEIGHT];
	int				row_shade[HEIGHT];
	uint8_t			*vignette;
	uint8_t			*pix_angle;
	t_vector		hurt_from;
	int				hurt_dir;
	double			flash;
	double			stage_time;
	int				shots;
	int				hits;
	int				secrets;
	int				secrets_total;
	int				p_prev;
	int				m_prev;
	int				lmb_prev;
	int				combo;
	int				combo_queued;
	double			combo_timer;
	double			combo_end;
	void			*audio;
	double			empty_cd;
	t_game_state	state;
	int				sp;
	int				val;
	int				check;
	int				hp;
	int				ammo;
	int				kills;
	int				total_enemies;
	int				moving;
	int				tab_prev;
	int				enter_prev;
	int				mouse_x;
	int				mouse_init;
	double			dt;
	double			time;
	double			hurt;
	double			hitmark;
	double			recoil;
	double			walk;
	double			sway;
	double			fade;
	double			msg_timer;
	double			end_timer;
}	t_cub;

void			ft_exit(const char *msg, t_cub *cub, int flag);
void			ft_error(t_cub *cub, int flag);
void			err_exit(char *str);
void			clean_cub(t_cub *cub);
void			sound_init(t_cub *cub);
void			sound_free(t_cub *cub);
void			sound_play(t_cub *cub, t_sound id, float vol);
void			sound_at(t_cub *cub, t_sound id, t_vector pos, float vol);
void			sound_enemy(t_cub *cub, t_sprite *s, t_sound id, float vol);
void			sound_keys(t_cub *cub);
void			knife_attack(t_cub *cub, int down, int pressed);
mlx_texture_t	*tick_knife(t_cub *cub);
void			clean_world(t_cub *cub);
void			free_line(char **line);
void			free_arr(void **arr);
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
char			*ft_itoa(int nb);
int				ft_len(long nb);
char			*ft_strjoin_v2(char *s1, char *s2);
void			str_copy(char *dst, char *src, int size);
void			str_add(char *dst, char *src);
void			num_add(char *dst, int n);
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
void			join_loaders(t_cub *cub);
void			*loader_routine(void *arg);
int				total_frames(t_cub *cub);
void			build_doors(t_cub *cub);
void			load_door(t_cub *cub, int i, int j);
void			load_hidden_door(t_cub *cub, int i, int j);
void			load_enemie(t_cub *cub, int i, int j, int *num);
int				resize_texture(mlx_texture_t *t, uint32_t w, uint32_t h);
mlx_texture_t	*load_overlay(char *path);
void			load_enemy_textures(t_cub *cub);
void			clear_loading_bar(mlx_texture_t *t);
void			make_pickup_textures(t_cub *cub);
double			*set_val(double x1, double x2, double x3, double x4);
void			find_player(t_cub *cub);
void			set_player_dir(t_cub *cub, char dir, int x, int y);
void			set_direction(t_cub *cub);
void			init_minimap(t_cub *cub);
void			init_window(t_cub *cub);
void			init_world(t_cub *cub);
void			init_stage_world(t_cub *cub);
void			load_stage_textures(t_cub *cub);
char			*stage_name(int i);
int				find_stage(char *path);
char			*stage_path(t_cub *cub, int idx);
void			unload_stage(t_cub *cub);
void			go_to_stage(t_cub *cub, int idx);
mlx_texture_t	*chose_texture(t_cub *cub);
void			raycast_calc(t_cub *cub, int ray);
void			dda_prep(t_cub *cub);
void			move_dda(t_cub *cub);
void			dda_perform(t_cub *cub, int ray);
void			pre_wall_tex(t_cub *cub);
void			walls_tex(t_cub *cub, int ray);
float			calculate_distance(t_cub *cub);
void			raycast(t_cub *cub);
void			door_info(t_cub *cub, t_doors *target, int ray);
void			add_door_ray(t_cub *cub, int ray);
void			render_assets(t_cub *cub);
void			ceil_texture(t_cub *cub, int ray, int y);
void			floor_texture(t_cub *cub, int ray, int y);
int				fog_shade(double distance);
uint32_t		tint_px(uint32_t px, int shade, int red, int white);
uint32_t		fog_px(uint32_t px, int shade);
void			transpose_texture(t_cub *cub, mlx_texture_t *t);
void			prepare_textures(t_cub *cub);
void			pre_calc(t_cub *cub, t_door_ray *ray, t_tex_door *tex,
					t_doors *door);
void			door_tex_coords(t_tex_door *tex, t_door_ray *ray,
				t_doors *door, mlx_texture_t *t);
void			tex_helper(t_cub *cub, t_door_ray *ray, t_doors *door,
					t_tex_door *tex);
void			door_text(t_cub *cub, t_door_ray *ray, t_doors *door);
void			door_t(t_cub *cub, t_door_ray *ray, t_doors *door);
void			render_door(t_cub *cub, t_doors *door);
int				bill_project(t_cub *cub, t_bill *b);
void			render_bill(t_cub *cub, t_bill *b);
void			enemy_bill(t_sprite *s, t_bill *b);
void			pickup_bill(t_cub *cub, t_pickup *p, t_bill *b);
void			build_draw_list(t_cub *cub);
void			sort_draw_list(t_draw *arr, int n);
double			dist_to(t_cub *cub, t_vector p);
void			blit_overlay(t_cub *cub, mlx_texture_t *tex, int ox, int oy);
void			dim_screen(t_cub *cub, int factor);
void			apply_effects(t_cub *cub);
t_rect			rect(int x, int y, int w, int h);
void			draw_rect(t_cub *cub, t_rect r, uint32_t color);
void			draw_hud(t_cub *cub);
void			draw_crosshair(t_cub *cub);
void			render_weapon(t_cub *cub);
int				anim_tick(int *frame, double *timer, int count, double dt);
void			update_weapon_anim(t_cub *cub);
void			init_texts(t_cub *cub);
void			set_text(t_cub *cub, int id, char *str);
void			show_msg(t_cub *cub, char *str);
void			draw_minimap(t_cub *cub);
void			draw_minimap_entities(t_cub *cub);
void			draw_tile_helper(t_cub *cub, t_vect_int pixel, uint32_t color);
void			tile_helper(t_cub *cub, int x, int y);
void			draw_circle_border(t_cub *cub, uint32_t color);
void			draw_tile(t_cub *cub, float x, float y, uint32_t color);
void			hooks(void *param);
void			handle_mouse(t_cub *cub);
void			render_frame(t_cub *cub);
void			intro_frame(t_cub *cub);
void			start_game(t_cub *cub);
void			update_game(t_cub *cub);
void			enter_end(t_cub *cub, t_game_state state);
void			reset_game(t_cub *cub);
void			setup_enemy_kind(t_cub *cub, t_sprite *s);
void			pause_game(t_cub *cub);
void			resume_game(t_cub *cub);
void			stats_text(t_cub *cub);
void			end_screen_keys(t_cub *cub);
int				key_pressed(t_cub *cub, keys_t key, int *prev);
void			player_input(t_cub *cub);
void			door_keys(t_cub *cub);
void			move_keys(t_cub *cub);
void			rotate_keys(t_cub *cub);
void			cursor_mode(t_cub *cub);
void			weapon_keys(t_cub *cub);
void			rotate(t_cub *cub, double rot_speed);
void			try_move(t_cub *cub, t_vector *pos, t_vector mv);
t_doors			*find_door(t_doors *doors, int x, int y);
char			map_cell(t_cub *cub, int x, int y);
int				cell_walkable(t_cub *cub, int x, int y);
int				bullet_blocked(t_cub *cub, int x, int y);
void			cast_ray_pre(t_cub *cub);
void			cast_ray_calc(t_cub *cub);
void			step_shot_ray(t_cub *cub);
double			bullet_depth(t_cub *cub);
void			shoot(t_cub *cub);
void			damage_enemy(t_cub *cub, t_sprite *s, int dmg);
void			hurt_player(t_cub *cub, int dmg, t_vector from);
void			update_enemies(t_cub *cub);
void			spawn_pickup(t_cub *cub, t_sprite *s);
void			update_pickups(t_cub *cub);
size_t			lst_size(t_doors *door);
t_doors			*lst_new_door(int x, int y, t_door_type type);
t_doors			*lst_add_door(t_doors **door, t_doors *new);
void			doors_clear(t_doors *doors);
void			rays_clear(t_doors *doors);
void			door_animation(t_doors *door, t_cub *cub);
t_doors			*target_door(t_doors *doors);
void			update_door(t_cub *cub);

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

#endif
