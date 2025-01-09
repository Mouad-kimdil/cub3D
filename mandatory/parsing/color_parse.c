/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_parse.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/08 16:48:24 by hel-asli          #+#    #+#             */
/*   Updated: 2025/01/08 16:48:26 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D.h"

int check_rgb(char *str)
{
    int i = 0;
    int j = 0;
    while (str[i])
    {
        if (str[i] == ',')
            j++;
        i++;
    }
    if (j != 2)
        return (1);
    return (0);
}

int big_num(char *num)
{
    int i;
    int j;

    i = 0;
    j = 0;
    while (num[i] && num[i] == '0')
    {
        i++;
    }
    while (num[i])
    {
        i++;
        j++;
    }
    if (j > 3)
        return (1);
    return (0);
}

void check_color(t_cub *cub, char **rgb)
{
    int i;

    i = 0;
    while (rgb[i])
    {
        if (!only_digit(rgb[i]))
            ft_exit("Error :\n rgb is 3 number >= 0 && <= 255\n", cub, 1);
        if (big_num(rgb[i]))
            ft_exit("Error :\n number to big for RGB\n", cub, 1);
        i++;
    }
}

int color_set(t_cub *cub, t_color *color, char *clean_line)
{
    int i = 0;
    char **sp;

    if (check_rgb(clean_line))
        ft_exit("Error :\n invalid ceil or floor value\n", cub, 1);
    sp = ft_splitv2(clean_line, ',');
    free(clean_line);
    if (!sp)
        ft_exit(MALLOC_FAILURE, cub, 1);
    if (arr_len(sp) != 3)
        ft_exit("Ceil && floor must have 3 int >= 0 && <= 255 rgb\n", cub, 1);
    check_color(cub, sp);
    int rgb[4];
    while (sp[i])
    {
        rgb[i] = atoi(sp[i]);
        i++;
    }
    color->r = rgb[0];
    color->g = rgb[1];
    color->b = rgb[2];
    arr_free(sp);
    return (0);
}

int  check_colors(t_color *color)
{
    if ((color->g >= 0 && color->g <= 255) &&
            (color->b >= 0 && color->b <= 255) &&
            (color->r >= 0 && color->r <= 255))
        return (1);
    return (0);
}

