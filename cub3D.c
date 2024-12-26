/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 23:15:36 by hel-asli          #+#    #+#             */
/*   Updated: 2024/12/26 23:23:11 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

int check_extension(char *file)
{
        int i = ft_strlen(file);
        printf("[%c]\n", file[i]);
        return (0);
}
int main(int ac, char **av)
{
        (void)av;
        t_cub cub;
        if (ac != 2)
                ft_exit(MSG_ERR);
        check_extension(av[1]); 
        cub.mlx = mlx_init(WIDTH, HEIGHT, "cub3D", false);
        if (!cub.mlx)
                ft_error();
        mlx_loop(cub.mlx);
        return (0);
}
