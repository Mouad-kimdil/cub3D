/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 23:15:36 by hel-asli          #+#    #+#             */
/*   Updated: 2024/12/27 22:48:37 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

int check_extension(char *file, char *end)
{
        char *ext = ft_strrchr(file, '.');
        if (!ft_strcmp(file, end))
                return (1);
        if (!ext)
                return (1);
        if (ft_strcmp(ext, end))
                return (1);

        return (0);
}

void basic_parse(int ac, char **av)
{
        if (ac != 2)
                ft_exit(MSG_ERR);
        if (check_extension(av[1], ".cub"))
                ft_exit(EXT_ERR);
}

void arr_free(char **str)
{
        int i = 0;
        if (str)
        {
                while (str[i])
                {
                        free(str[i]);
                        i++;
                }
                free(str);
        }
}

char *rm_new_line(char *str)
{
        char    **sp;
        char    *ptr;

        sp = ft_split(str);
        if (!sp)
                return (NULL);
        if (arr_len(sp) == 3 && sp[2][0] == '\n')
                sp[2] = NULL;
        if (arr_len(sp) != 2)
                ft_exit("Map Not Valid");
        ptr = strdup(sp[1]);
        if (ptr && ptr[ft_strlen(ptr) - 1] == '\n')
                ptr[ft_strlen(ptr) - 1] = '\0';
        arr_free(sp);
        return (ptr);
}

int empty_line(char *line)
{
        size_t i = 0;
        while (line[i])
        {
                if (line[i] != 32 && line[i] != '\t' && line[i] != '\n')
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

int color_set(t_color *color, char *clean_line)
{
        char **sp;

        sp = ft_splitv2(clean_line, ',');
        //free(clean_line);
        if (!sp)
                return (1);
        if (arr_len(sp) != 3)
                ft_exit("Map Not Valid");
        int i = 0;
        int rgb[4];
        while (sp[i])
        {
                if (!only_digit(sp[i]))
                {
                        return (2); // free && print_err && exit
                }
                rgb[i] = atoi(sp[i]);
                i++;
        }
        color->r = rgb[0];
        color->g = rgb[1];
        color->b = rgb[2];
        color->a = 1;
        return (0);
}

size_t arr_len(char **arr)
{
        size_t i;

        i = 0;
        if (!arr)
                return (0);
        while (arr[i])
                i++;
        return (i);
}

char **add_arr(char **arr, char *str)
{
        char    **new_arr;
        size_t  len;
        int     i;

        len = arr_len(arr);
        i = 0;
        new_arr = malloc(sizeof(char *) * (len + 2));
        if (!new_arr)
                return (NULL);
        while (arr && arr[i])
        {
                new_arr[i] = arr[i];
                i++;
        }
        if (str)
                new_arr[i++] = strdup(str);
        new_arr[i] = NULL; 
        return (new_arr);
}

int only_one(char *str)
{
        size_t i;

        i = 0;
        if (!str)
                return (0);
        if (!str[0])
                return (0);
        while (str[i] && (str[i] == '1' || str[i] == 32 || str[i] == '\t' || str[i] == '\n'))
        {
                i++;
        }
        if (i == ft_strlen(str))
                return (1);

        return (0);
}

int set_grid(t_cub *cub, char *line, int *i)
{
        cub->map.map = add_arr(cub->map.map, line);
        free(line);
        while (true)
        {
                line = get_next_line(cub->map.fd);
                if (!line)
                        break;
                else if (empty_line(line))
                {
                        free(line);
                        ft_exit("Map Not Valid\n");
                }
                else if (only_one(line))
                {
                        *i += 1;
                        cub->map.map = add_arr(cub->map.map, line);
                        free(line);
                        break ;
                }
                else
                        cub->map.map = add_arr(cub->map.map, line);
                free(line);
        }
        return (0);
}

void init_info(char *info[7])
{
        info[0] = "NO";
        info[1] = "SO";
        info[2] = "WE";
        info[3] = "EA";
        info[4] = "F";
        info[5] = "C";
        info[6] = NULL;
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
                if (color_set(&cub->map.floor, value) == 2)
                        ft_exit("Map Not Valid");
        }
        else if (!ft_strncmp(key, "C", 2))
        {
                if (color_set(&cub->map.ceil, value) == 2)
                        ft_exit("Map Not Valid");
        }
}


int set_info(char *key, char *line, t_cub * cub, int f)
{
        char *exts[4] = {".png", ".xpm", ".xpm42", NULL};
       char *text = rm_new_line(line); 
       if (!text)
                ft_exit("Error\n");
        int i = 0;
        if (f)
        {
                while (exts[i])
                {
                        if (!check_extension(text, exts[i])) // check if exits
                        {
                                set_info_helper(text, cub, key);
                                return (1);
                        }
                        i++;
                }
                if (exts[i] == NULL)
                        return (free(text), ft_exit("texture ext"), 0);
        }
        else if (!f)
        {
                while (text[i])
                {
                        if (text[i] == ',' && text[i + 1] == ',')
                                return (free(text), ft_exit("color   "), 0);
                        else
                                set_info_helper(text, cub, key);
                        i++;
                }
        }

        return (0);
}

int     check_line(char *info[7], char *line, t_cub *cub)
{
        int i = 0;
        while (info[i])
        {
                if (starts_with(line, info[i]))
                {
                        if (!ft_strcmp(info[i], "F") || !ft_strcmp(info[i], "C")) 
                                set_info(info[i], line, cub, 0);
                        else
                                set_info(info[i], line, cub, 1);
                        return (0);
                }
                i++;
        }
        return (1);
}

void read_map(char *file, t_cub *cub)
{
        char *line;
        cub->map.fd = open(file, O_RDONLY);
        char *info[7];

        init_info(info);
        if (cub->map.fd < 0)
                ft_exit("File Not Found\n");


        int i = 0;
        line = NULL;
        while (true)
        {
                line = get_next_line(cub->map.fd);
                if (!line)
                        ft_exit("Map Not Valid");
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
                        ft_exit("Map Not Valid");
                }
                free(line);
                i++;
        }

        if (i != 6)
                ft_exit("Map Not Valid");
        set_grid(cub, line, &i);
        if (i != 7)
                ft_exit("Map Not Valid");
}

void print_cub(t_cub *cub)
{
        printf("--------------------------------------------\n");
        printf("color ceil : %d-%d-%d-%d\n", cub->map.ceil.a, cub->map.ceil.b, cub->map.ceil.g, cub->map.ceil.r);
        printf("color floor : %d-%d-%d-%d\n", cub->map.floor.a, cub->map.floor.b, cub->map.floor.g, cub->map.floor.r);
        printf("no : [%s]\n", cub->map.north_texture);
        printf("so : [%s]\n", cub->map.south_texture);
        printf("ea : [%s]\n", cub->map.east_texture);
        printf("we : [%s]\n", cub->map.west_texture);
        if (cub->map.map)
        {
                for (int i = 0; cub->map.map[i];i++)
                        printf("%s", cub->map.map[i]);
        }
        else
                printf("map : (null)\n");
        printf("--------------------------------------------\n");
}

int main(int ac, char **av)
{
        t_cub cub;

        memset(&cub, 0, sizeof(t_cub));
        cub.map.fd = -1;
        print_cub(&cub);
        basic_parse(ac, av);
        read_map(av[1], &cub);
        print_cub(&cub);
        cub.mlx = mlx_init(WIDTH, HEIGHT, "cub3D", false);
        if (!cub.mlx)
                ft_error();
        mlx_loop(cub.mlx);
        return (0);
}
