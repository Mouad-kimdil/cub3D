/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/28 00:43:16 by hel-asli          #+#    #+#             */
/*   Updated: 2024/12/28 08:06:58 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3D.h"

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

void basic_parse(t_cub *cub, int ac, char **av)
{
        if (ac != 2)
                ft_exit(MSG_ERR, cub, 1);
        if (check_extension(av[1], ".cub"))
                ft_exit(EXT_ERR, cub, 1);
}

char *rm_new_line(t_cub * cub, char *str)
{
        char    **sp;
        char    *ptr;

        sp = ft_split(str);
        if (!sp)
                return (NULL);
        if (arr_len(sp) == 3 && sp[2][0] == '\n')
        {
                free(sp[2]);
                sp[2] = NULL;
        }
        if (arr_len(sp) != 2)
        {
                arr_free(sp);
                ft_exit("Map Not Vjjjalid", cub, 1);
        }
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
