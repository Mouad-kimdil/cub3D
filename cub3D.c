/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 23:15:36 by hel-asli          #+#    #+#             */
/*   Updated: 2024/12/28 08:20:19 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

int color_set(t_cub *cub, t_color *color, char *clean_line)
{
        int     x = 0;
        int     j = 0;
        char **sp;
        
        
        while (clean_line[x])
        {
                if (clean_line[x] == ',')
                        j++;
                x++;
        }
        if (j != 2)
                return (free(clean_line), 2);
        sp = ft_splitv2(clean_line, ',');
        free(clean_line);
        if (!sp)
                return (1);
        if (arr_len(sp) != 3)
                ft_exit("Map Not Valid", cub, 1);
        int i = 0;
        int rgb[4];
        while (sp[i])
        {
                if (!only_digit(sp[i]))
                {
                        arr_free(sp);
                        return (2); // free && print_err && exit
                }
                rgb[i] = atoi(sp[i]);
                i++;
        }
        color->r = rgb[0];
        color->g = rgb[1];
        color->b = rgb[2];
        color->a = 1;
        arr_free(sp);
        return (0);
}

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
int set_grid(t_cub *cub, char *line)
{
        cub->map.map = add_arr(cub->map.map, line);
        free(line);
        while (true)
        {
                line = get_next_line(cub->map.fd);
                if (!line)
                        break;
                cub->map.map = add_arr(cub->map.map, line);
                if (only_one(line))
                {
                        free(line);
                        break ;
                }
                free(line);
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
        char *exts[4] = {".png", ".xpm", ".xpm42", NULL};
        char *text = rm_new_line(cub, line); 
       if (!text)
                ft_exit("Error\n", cub, 1);
        int i = 0;
        if (f)
        {
                while (exts[i])
                {
                        if (!check_extension(text, exts[i])) // check if exits
                        {
                                set_info_helper(text, cub, *key);
                                *key = "";
                                return (1);
                        }
                        i++;
                }
                if (exts[i] == NULL)
                        return (free(text), 0);
        }
        else if (!f)
        {
                set_info_helper(text, cub, *key);
                *key = "";
        }

        return (1);
}

int check_rest(t_cub *cub)
{
        char *line = NULL;
        while (true)
        {
                line =get_next_line(cub->map.fd);
                if (!line)
                        break;
                if (!empty_line(line))
                {
                        printf("[[%s", line);
                        return (1);
                }
                free(line);
        }
        return (0);
}

void read_map(char *file, t_cub *cub)
{
        char *line;
        cub->map.fd = open(file, O_RDONLY);
        char *info[7];

        init_info(info);
        if (cub->map.fd < 0)
                ft_exit("File Not Found\n", cub, 1);
        int i = 0;
        line = NULL;
        while (true)
        {
                line = get_next_line(cub->map.fd);
                if (!line)
                        ft_exit("Map --- Not Valid\n", cub, 1);
                else if (empty_line(line))
                {
                        free(line);
                        continue ;
                }
                else if (only_one(line))
                        break ;
                if (check_line(info, line, cub))
                {
                        free(line);
                        ft_exit("Map -- Not Valid\n", cub, 1);
                }
                free(line);
                i++;
        }

        if (i != 6)
        {
                free(line);
                ft_exit("Map :Not Valid\n", cub, 1);
        }
        set_grid(cub, line);
        if (check_rest(cub))
                ft_exit("Map :Not Valid\n", cub, 1);
        parse_map_content(cub);
}

void print_cub(t_cub *cub)
{
        printf("\e[0;31m");
        printf("--------------------------------------------\n");
        printf("color ceil : %d-%d-%d-%d\n", cub->map.ceil.a, cub->map.ceil.b, cub->map.ceil.g, cub->map.ceil.r);
        printf("color floor : %d-%d-%d-%d\n", cub->map.floor.a, cub->map.floor.b, cub->map.floor.g, cub->map.floor.r);
        printf("no : [%s]\n", cub->map.north_texture);
        printf("so : [%s]\n", cub->map.south_texture);
        printf("ea : [%s]\n", cub->map.east_texture);
        printf("we : [%s]\n", cub->map.west_texture);
        if (cub->map.dup_map)
        {
                for (int i = 0; cub->map.dup_map[i]; i++)
                        printf("[%s]\n", cub->map.dup_map[i]);
        }
        else
                printf("map : (null)\n");
        printf("--------------------------------------------\n");
        printf("\e[0;37m");
}

int main(int ac, char **av)
{
        t_cub cub;

        memset(&cub, 0, sizeof(t_cub));
        cub.map.fd = -1;
        basic_parse(&cub, ac, av);
        read_map(av[1], &cub);
        cub.mlx = mlx_init(WIDTH, HEIGHT, "cub3D", false);
        if (!cub.mlx)
                ft_error(&cub, 1);
        mlx_loop(cub.mlx);
        mlx_terminate(cub.mlx);
        clean_cub(&cub);
        return (0);
}
