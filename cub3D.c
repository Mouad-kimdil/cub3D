/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 23:15:36 by hel-asli          #+#    #+#             */
/*   Updated: 2024/12/31 12:52:05 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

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

/*
   int check_line_char(char *line)
   {
   int i = 0;
   while (line[i])
   {
   if (!str_include("NSWE01\n \t", line[i]))
   return (1);
   i++;
   }
   return (0);
   }
   */

int only_map_chars(char *str)
{
    int i;

    i = 0;
    while (str[i])
    {
        if (!str_include("10NSWE \t\n", str[i]))
            return (1);
        i++;
    }
    return (0);
}

int set_grid(t_map *map)
{
    map->map = add_arr(map->map, map->line);
    free_line(&map->line);
    while (true)
    {
        map->line = get_next_line(map->fd);
        if (!map->line)
            break;
        if (empty_line(map->line))
            return (free_line(&map->line), 0);
        map->map = add_arr(map->map, map->line);
        if (only_map_chars(map->line))
            return (free_line(&map->line), 1);
        free_line(&map->line);
    }
    return (0);
}

void set_info_helper(char *value, t_cub *cub, char *key)
{
    if (!ft_strncmp(key, "NO", 2))
        cub->map.north_texture = value; // check for NULL
    else if (!ft_strncmp(key, "SO", 2))
        cub->map.south_texture = value;
    else if (!ft_strncmp(key, "WE", 2))
        cub->map.west_texture = value;
    else if (!ft_strncmp(key, "EA", 2))
        cub->map.east_texture = value;
    else if (!ft_strncmp(key, "F", 2))
    {
        if (color_set(cub, &cub->map.floor, value) == 2)
            ft_exit("Map Not Valid", cub, 1);
    }
    else if (!ft_strncmp(key, "C", 2))
    {
        if (color_set(cub, &cub->map.ceil, value) == 2)
            ft_exit("Map Not Valid", cub, 1);
    }
}


int set_info(char **key, char *line, t_cub * cub, int f)
{
    char *text = rm_new_line(cub, line); 
    if (!text)
        ft_exit("Error\n", cub, 1);
    if (f)
    {
        if (check_extension(text, ".png")) // check if exits
            return (free(text), 0);
        set_info_helper(text, cub, *key);
        *key = "";
    }
    else if (!f)
    {
        set_info_helper(text, cub, *key);
        *key = "";
    }

    return (1);
}

int check_rest(t_map *map)
{
    while (true)
    {
        map->line =get_next_line(map->fd);
        if (!map->line)
            break;
        if (!empty_line(map->line))
            return (free_line(&map->line), 1);
        free_line(&map->line);
    }
    return (0);
}

void comp_read(t_cub *cub, t_map *map)
{
    if (set_grid(map))
        ft_exit("Error :\n InValid Char In Map\n", cub, 1);
    if (check_rest(map))
        ft_exit("Error :\n InValid Map Content expec (TEXT ->  CL -> MAP)\n", cub, 1);  
}


void read_map(t_cub *cub)
{
    int i;

    i = 0;
    while (true)
    {
        cub->map.line = get_next_line(cub->map.fd);
        if (!cub->map.line)
            ft_exit(INVALID_MAP, cub, 1);
        else if (empty_line(cub->map.line))
        {
            free_line(&cub->map.line);
            continue ;
        }
        else if (only_one(cub->map.line))
            break ;
        if (check_line(cub, &cub->map, cub->map.line))
        {
            free_line(&cub->map.line);
            ft_exit("Error :\n Map Not Valid (Texture || Color) Prob\n", cub, 1);
        }
        (1) && (free_line(&cub->map.line), i++);
    }
    if (i != 6)
    {
        free_line(&cub->map.line);
        ft_exit("Map :Not Valid (Texutre || Color) Pro\n", cub, 1);
    }
    comp_read(cub, &cub->map);
}

void print_cub(t_cub *cub)
{
    printf("\e[0;31m");
    printf("--------------------------------------------\n");
    printf("color ceil : %d-%d-%d\n",cub->map.ceil.b, cub->map.ceil.g, cub->map.ceil.r);
    printf("color floor : %d-%d-%d\n", cub->map.floor.b, cub->map.floor.g, cub->map.floor.r);
    printf("no : [%s]\n", cub->map.north_texture);
    printf("so : [%s]\n", cub->map.south_texture);
    printf("ea : [%s]\n", cub->map.east_texture);
    printf("we : [%s]\n", cub->map.west_texture);
    if (cub->map.map)
    {
        for (int i = 0; cub->map.map[i]; i++)
            printf("[%s]\n", cub->map.map[i]);
    }
    else
        printf("map : (null)\n");
    printf("--------------------------------------------\n");
    printf("\e[0;37m");
}

int main(int ac, char **av)
{
    t_cub cub;

    ft_memset(&cub, 0, sizeof(t_cub));
    cub.map.fd = -1;
    basic_parse(&cub, ac, av);
    read_map(&cub);
    parse_map_content(&cub);
    cub.mlx = mlx_init(WIDTH, HEIGHT, "cub3D", false);
    if (!cub.mlx)
        ft_error(&cub, 1);
    mlx_loop(cub.mlx);
    mlx_terminate(cub.mlx);
    clean_cub(&cub);
    return (0);
}
