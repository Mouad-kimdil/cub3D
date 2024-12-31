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
# include "get_next_line/get_next_line.h"
# include "MLX42/include/MLX42/MLX42.h"


# define MSG_ERR "Error : \n expected : ./cub3D <map.cub>\n"
# define EXT_ERR "Error :\n map format must be <*.cup>\n"
# define MALLOC_FAILURE "Error :\n Malloc Failure\n"
# define TEXT_ERR_MSG "Error :\n Expected one Path per Texture\n"
# define OPEN_MSG "Error :\n Can't Open File\n"
# define INVALID_MAP "Error :\n Map must contain Textures and Colors First than map\n"


# define WIDTH 800
# define HEIGHT 800

typedef struct s_color
{
    int r;
    int g;
    int b;
} t_color;

typedef struct s_map
{
    int         fd;
    char        **map;
    char        **dup;
    char        *line;
    char         *ids[7];
    char         *north_texture;
    char         *south_texture;
    char         *west_texture;
    char         *east_texture;
    t_color      ceil;
    t_color      floor;
} t_map;

typedef struct s_cub
{
    mlx_t        *mlx;
    t_map        map;
    int          ceil_color;
    int          floor_color;
} t_cub;

typedef	struct s_cube
{
    mlx_t           *mlx;
    mlx_image_t     *img;
    char            **mapp;
    int            fd;
}	t_cube;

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

#endif

