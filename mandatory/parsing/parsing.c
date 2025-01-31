/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/08 16:46:02 by hel-asli          #+#    #+#             */
/*   Updated: 2025/01/08 16:46:03 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D.h"

int only_map_chars(char *str)
{
    int i;

    i = 0;
    while (str[i])
    {
        if (!str_include("10NSWE \t\n", str[i])) // remove the inner loop .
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
        cub->textures.north.path = value;
    else if (!ft_strncmp(key, "SO", 2))
        cub->textures.south.path = value;
    else if (!ft_strncmp(key, "WE", 2))
        cub->textures.west.path = value;
    else if (!ft_strncmp(key, "EA", 2))
        cub->textures.east.path = value;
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
        if (check_extension(text, ".png"))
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


