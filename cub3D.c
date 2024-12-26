/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 23:15:36 by hel-asli          #+#    #+#             */
/*   Updated: 2024/12/26 23:59:09 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

int check_extension(char *file)
{
        int cmp = ft_strlen(file) - 4;
        int i = 0;
        if (file[i] == '.')
                return (1);
        while (i < cmp && file[i])
        {
                i++;
        }
        if (ft_strcmp(&file[i], ".cub"))
                return (1);
        return (0);
}

void basic_parse(int ac, char **av)
{
        if (ac != 2)
                ft_exit(MSG_ERR);
        if (check_extension(av[1]))
                ft_exit(EXT_ERR);
}

int main(int ac, char **av)
{
        t_cub cub;

        basic_parse(ac, av);
        cub.mlx = mlx_init(WIDTH, HEIGHT, "cub3D", false);
        if (!cub.mlx)
                ft_error();
        mlx_loop(cub.mlx);
        return (0);
}
