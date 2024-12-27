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


# define MSG_ERR "expected : ./cub3D <map.cub>\n"
# define EXT_ERR "map format must be <*.cup>"

# define WIDTH 800
# define HEIGHT 800

typedef struct s_color
{
        int r;
        int g;
        int b;
        int a;
} t_color;

typedef struct s_map
{
        int          fd;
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
int     ft_strcmp(const char *s1, const char *s2);
int     starts_with(char *line, char *str);
char	**ft_split(char const *s);
int     ft_strncmp(const char *s1, const char *s2, size_t n);
int     ft_is_space(char c);
size_t  arr_len(char **arr);
char	**ft_splitv2(char const *s, char c);
char	*ft_strrchr(char *s, int c);

#endif

