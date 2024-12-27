/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 23:15:36 by hel-asli          #+#    #+#             */
/*   Updated: 2024/12/27 01:02:47 by hel-asli         ###   ########.fr       */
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

char *rm_new_line(char *str)
{
        char    *new;
        int     i;
        int     j;

        i = 0;
        j = 0;
        new = malloc(sizeof(char) * ft_strlen(str) + 1);
        if (!new)
                return (NULL);
        while (str[i])
        {
                if (str[i] != ' ' && str[i] != '\n')
                        new[j++] = str[i];
                i++;
        }
        new[j] = '\0';
        return (new);
}

int empty_line(char *line)
{
        int i = 0;
        while (line[i])
        {
                if (line[i] != ' ' || line[i] != '\t' || line[i] == '\n')
                        return (0);
                i++;
        }
        return (1);
}

int only_digit(char *str)
{
        int  i = 0;
        while (str[i])
        {
                if (!(str[i] >= '0' && str[i] <= '9'))
                        return (0);
                i++;
        }
        return (1);
}

int floor_set(t_color *color, char *line)
{
        char *clean_line;
        char **sp;

        clean_line = rm_new_line(line + 2);
        if (!clean_line)
                return (1); // return and free .
         
        sp = ft_split(clean_line, ',');
        if (!sp)
                return (1);
        int i = 0;
        int rgb[4];
        while (sp[i])
        {
                if (!only_digit(sp[i]))
                        return (2); // free && print_err && exit
                rgb[i] = atoi(sp[i]);
                i++;
        }
        color->r = rgb[0];
        color->g = rgb[1];
        color->b = rgb[2];
        color->a = 1;
        return (0);
}

void read_map(char *file, t_cub *cub)
{
        cub->map.fd = open(file, O_RDONLY);
        if (cub->map.fd < 0)
                ft_exit("File Not Found\n");
        char *line;

        line = NULL;
        while (true)
        {
                line = get_next_line(cub->map.fd);
                if (!line)
                        break ;
                if (empty_line(line))
                        continue ;
                if (starts_with(line, "NO "))
                        cub->map.north_texture = rm_new_line(line + 3); // check for NULL
                else if (starts_with(line, "SO "))
                        cub->map.south_texture = rm_new_line(line + 3);
                else if (starts_with(line, "WE "))
                        cub->map.west_texture = rm_new_line(line + 3);
                else if (starts_with(line, "EA "))
                        cub->map.east_texture = rm_new_line(line + 3);
                else if (starts_with(line, "F "))
                        floor_set(&cub->map.floor, line);
                else if (starts_with(line, "C "))
                        floor_set(&cub->map.ceil, line);
                free(line);
        }
}

int main(int ac, char **av)
{
        t_cub cub;

        basic_parse(ac, av);
        read_map(av[1], &cub);
        cub.mlx = mlx_init(WIDTH, HEIGHT, "cub3D", false);
        if (!cub.mlx)
                ft_error();
        mlx_loop(cub.mlx);
        return (0);
}
