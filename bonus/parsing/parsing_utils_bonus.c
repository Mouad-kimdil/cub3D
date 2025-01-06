/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/28 00:43:16 by hel-asli          #+#    #+#             */
/*   Updated: 2025/01/06 11:35:34 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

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

void    err_exit(char *str)
{
        ft_putstr_fd(str, STDERR_FILENO);
        exit(EXIT_FAILURE);
}

void basic_parse(t_cub *cub, int ac, char **av)
{
    if (ac != 2)
        err_exit(MSG_ERR);
    if (check_extension(av[1], ".cub"))
        err_exit(EXT_ERR);
    ft_memset(cub, 0, sizeof(t_cub));
    cub->map.fd = open(av[1], O_RDONLY);
    if (cub->map.fd < 0)
        ft_exit(OPEN_MSG, cub, 0);
    init_info(cub->map.ids);
}

char *rm_new_line(t_cub * cub, char *str)
{
    char    **sp;
    char    *ptr;

    sp = ft_split(str);
    if (!sp)
        ft_exit(MALLOC_FAILURE, cub, 1);
    if (arr_len(sp) == 3 && sp[2][0] == '\n')
        (1) && (free(sp[2]), sp[2] = NULL);
    if (arr_len(sp) != 2)
    {
        arr_free(sp);
        ft_exit(TEXT_ERR_MSG, cub, 1);
    }
    ptr = ft_strdup(sp[1]);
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
