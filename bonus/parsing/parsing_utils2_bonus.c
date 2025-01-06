/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/31 10:59:00 by hel-asli          #+#    #+#             */
/*   Updated: 2025/01/06 11:29:03 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

int only_one(char *str)
{
    int i;

    i = 0;
    if (!str)
        return (0);
    if (!str[0] || str[0] == '\n')
        return (0);
    while (str[i] && (str[i] == '1' || str[i] == 32 || str[i] == '\t' || str[i] == '\n'))
    {
        i++;
    }
    if (i == ft_strlen(str))
        return (1);

    return (0);
}

void init_info(char *info[8])
{
    info[0] = "NO";
    info[1] = "SO";
    info[2] = "WE";
    info[3] = "EA";
    info[4] = "F";
    info[5] = "C";
    info[6] = "SP";
    info[7] = NULL;
}

int     check_line(t_cub *cub, t_map *map, char *line)
{
    int i = 0;
    while (map->ids[i])
    {
        if (starts_with(line, map->ids[i]))
        {
            if (!ft_strcmp(map->ids[i], "F") || !ft_strcmp(map->ids[i], "C")) 
            {
                if (!set_info(&map->ids[i], line, cub, 0))
                    return (1);
            }
            else if (!set_info(&map->ids[i], line, cub, 1))
                    return (1);
            return (0);
        }
        i++;
    }
    return (1);
}
