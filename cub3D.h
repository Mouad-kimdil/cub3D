/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 23:02:14 by hel-asli          #+#    #+#             */
/*   Updated: 2024/12/26 23:16:59 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <math.h>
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
} t_color;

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
   mlx_t        *mlx;
   t_map        map;
   int          ceil_color;
   int          floor_color;
} t_cub;

typedef	struct s_cub
{
	void	*mlx;
	void	*img;
	char	**mapp;
	int		fd;
}	t_cub;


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
size_t  ft_strlen(const char *str);
void    ft_exit(const char *msg);
void    ft_error(void);

#endif

