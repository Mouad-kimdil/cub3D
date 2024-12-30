/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/28 05:02:20 by hel-asli          #+#    #+#             */
/*   Updated: 2024/12/30 17:14:06 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3D.h"

int     check_texture(t_map *map)
{
        char *texts[5];
        int i = 0;
        int fd;

        texts[0] = map->north_texture;
        texts[1] = map->south_texture;
        texts[2] = map->west_texture;
        texts[3] = map->east_texture;
        texts[4] = NULL;

        while (texts[i])
        {
            fd = open(texts[i], O_RDONLY);
            if (fd == -1)
            {
                return (1);
            }
            close(fd);
            i++;
        }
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

int    check_boundries(char *line)
{
    int l = ft_strlen(line);
    char *a = line;
    char *b = line + l -1;
    while (a && *a && ft_is_space(*a))
    {
        a++;
    }
    while (b && *b && ft_is_space(*b))
    {
        b--;
    }
    if (*a == '1' && *b == '1')
        return (0);
    return (1);
}

int count_char(char *str)
{
    int i = 0;
    int j = 0;
    while (str[i])
    {
        if (str[i] == 'N' || str[i] == 'S' || str[i] == 'E' || str[i] == 'W')
            j++;
        i++;
    }

    return (j);
}

int check_map(t_map *map)
{
    int i = 0;
    int p = 0;
    int l = arr_len(map->map);
    while (map->map[i])
    {
        if (map->map[i][ft_strlen(map->map[i]) - 1] == '\n')
            map->map[i][ft_strlen(map->map[i]) - 1] = '\0';
        if (empty_line(map->map[i]))
            return (1);
        if (i == 0 || i == l - 1)
        {
            if (!only_one(map->map[0]) || !only_one(map->map[l - 1]))
                return (1);
        }
        else if (check_boundries(map->map[i]))
            return (1);
        p += count_char(map->map[i]);
        if (p > 1)
            return (1);
        i++;
    }
    if (p == 0)
        return (1);
    return (0);
}

char **dup_map(t_map *map)
{
    char **dup_map = malloc(sizeof(char *) * (arr_len(map->map) + 1));
    if (!dup_map)
        return (NULL);
    int i = 0;
    while (map->map[i])
    {
        dup_map[i] = strdup(map->map[i]);
        if (!dup_map[i])
            return (NULL); // free in failure
        i++;
    }
    dup_map[i] = NULL;
    return (dup_map);
}

int longest_len(char **map)
{
    int i = 0;
    int l = 0;
    int m = 0;
    while (map[i])
    {
        l =  ft_strlen(map[i]);
        if (l > m)
            m = l;
        i++;
    }
    return (m);
}

char *normalise_line(char *str, size_t l)
{
        char*   ptr;
        size_t  i = 0;
        ptr = malloc(sizeof(char) * (l + 1));
        if (!ptr)
                return (NULL);
       while (str[i])
       {
               ptr[i] = str[i];
               i++;
       }
       while (i < l)
       {
               ptr[i] = '*';
               i++;
       }
       ptr[i] = '\0';
       return (ptr);
}

void normalise_map(t_map *map)
{
        int i = 0;
        int l = longest_len(map->dup);
        char *tmp;
        while (map->dup[i])
        {
                if (ft_strlen(map->dup[i]) != l)
                {
                        tmp = normalise_line(map->dup[i], l);
                        free(map->dup[i]);
                        map->dup[i] = tmp;
                }
                i++;         
        }
}

int space_count(char *str)
{
        int i = 0;
        while (str[i] && ft_is_space(str[i]))
                        i++;
        return (i);
}

// int check_way(char **map, int i, int j)
// {
//         if (j > 0 && map[i][j - 1] != '1')
//                 return (1);
//         while (map[i][j] && ft_is_space(map[i][j]))
//                 j++;
//         if (map[i][j] != '1' && map[i][j] != '\0')
//                 return (1);
//         return (0);
// }

// int check_up_down(char **map, int i, int j, int x)
// {
//         int k = 0;
//         int t = 0;

//         k = space_count(&map[i][j]);
//         while (map[i + x][j] && t <= k)
//         {
//                 if (!ft_is_space(map[i + x][j]) && map[i + x][j] != '1')
//                         return (1);
//                 j++;
//                 t++;
//         }
//         return (0);
// }

int check_way(char **map, int i, int j)
{
        if (j > 0 && map[i][j - 1] != '1' && !ft_is_space(map[i][j - 1]))
                return (1);
        while (map[i][j] && ft_is_space(map[i][j]))
                j++;
        if (map[i][j] && map[i][j] != '1' && !ft_is_space(map[i][j]))
                return (1);
                
        return (0);
}

int check_up_down(char **map, int i, int j, int x)
{
        int s = space_count(&map[i][j]);
        int n;
        
        if (i + x < 0 || !map[i + x])
                return (1);
        n = j;
        while (n < j + s)
        {
                if (!map[i + x][n])
                        return (1);
                if (!ft_is_space(map[i + x][n]) && map[i + x][n] != '1')
                        return (1);
                n++;
        }
        return (0);
}

int check_helper(char **map, int i, int j)
{
        if (i > 0 && check_up_down(map, i, j, -1))
                return (1);
        if (map[i + 1] && check_up_down(map, i, j, 1))
                return (1);
        if (check_way(map, i, j))
                return (1);
        return (0);
}

int check_space_bound(t_map *map)
{
        int i = 0;
        int j = 0;
        while (map->dup_map[i])
        {
                j = 0;
                while (map->dup_map[i][j])
                {
                        if (ft_is_space(map->dup_map[i][j]))
                        {
                                if (check_helper(map->dup_map, i, j))
                                {
                                        return (1);
                                }
                                j += space_count(&map->dup_map[i][j]);
                        }
                        else
                                j++;
                }
                i++;
        }
        return (0);
}

int check_map_spaces(t_cub *cub)
{
    cub->map.dup_map = dup_map(&cub->map); 
    if (!cub->map.dup_map)
        ft_exit("malloc", cub, 1);
    normalise_map(&cub->map);
    for (int i = 0; cub->map.dup[i]; i++)
    {
        printf("%s\n", cub->map.dup[i]);
    }
    if (check_space_bound(&cub->map))
            return (1);
    return (0);
}

int in_bounds(t_map *map, int x, int y)
{
    return (x >= 0 && y >= 0 && x < arr_len(map->dup) && y < ft_strlen(map->dup[x]));
}

void flood_fill_recursive(t_map *map, int x, int y)
{
    if (!in_bounds(map, x, y))
        return;

    if (map->dup[x][y] == '1' || map->dup[x][y] == 'V' || map->dup[x][y] == 'B')
        return;

    if (map->dup[x][y] == '0')
        map->dup[x][y] = 'V';
    if (map->dup[x][y] == 32 || map->dup[x][y] == '\t')
        map->dup[x][y] = 'B';
    flood_fill_recursive(map, x - 1, y);
    flood_fill_recursive(map, x + 1, y);
    flood_fill_recursive(map, x, y - 1);
    flood_fill_recursive(map, x, y + 1);
}

int check_place(char **dup, int i, int j)
{
        if (i > 0  && j >= ft_strlen(dup[i - 1]))
                        return (1);
        if (dup[i + 1] &&  j >= ft_strlen(dup[i + 1]))
                        return (1);
        return (0);
}


int is_valid_map(t_map *map)
{
        int i = 0;
        int  j = 0;
        while (map->dup[i])
        {
                j = 0;
                while (map->dup[i][j])
                {
                        if (map->dup[i][j] == 'V' && check_place(map->dup, i, j))
                                        return (1);
                        j++;
                }
                i++;
        }
        return (0);
}

int check_player_escape(t_map *map)
{
        int player[2];
        map->dup = dup_map(map);

        int i = 0;
        int j = 0;
        int f = 0;
        player[0] = -1;
        player[1] = -1;
        while (map->dup[i])
        {
                j = 0;
                while (map->dup[i][j])
                {
                        if (str_include("NSWE", map->dup[i][j]))
                        {
                                f = 1;
                                player[0] = i; 
                                player[1] = j;
                                break ;
                        }
                        j++;
                }
                if (f)
                        break;
                i++;
        }
    if (player[0] != -1 && player[1] != -1)
        flood_fill_recursive(map, player[0], player[1]);
    return (0);
}



void parse_map_content(t_cub *cub)
{
//     if (check_texture(&cub->map))
//         ft_exit("Error  -Texture", cub, 1);
    if (!check_colors(&cub->map.ceil) || !check_colors(&cub->map.floor))
        ft_exit("Error Color", cub, 1);         
    if (check_map(&cub->map))
        ft_exit("Error ----**  Mapp", cub, 1);         
    if (check_player_escape(&cub->map))
        ft_exit("gggggg", cub, 1);
    if (check_map_spaces(cub))
        ft_exit("Error  space map", cub, 1);         
    print_cub(cub);

}

