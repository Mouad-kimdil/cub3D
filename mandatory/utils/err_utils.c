/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   err_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 23:12:49 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/24 21:00:08 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D.h"

void	ft_exit(const char *msg, t_cub *cub, int flag)
{
	if (flag)
		clean_cub(cub);
	ft_putstr_fd(msg, STDERR_FILENO);
	exit(EXIT_FAILURE);
}

void	ft_error(t_cub *cub, int flag)
{
	if (flag)
		clean_cub(cub);
	ft_putstr_fd(mlx_strerror(mlx_errno), STDERR_FILENO);
	exit(EXIT_FAILURE);
}

void	comp_read(t_cub *cub, t_map *map)
{
	if (set_grid(map))
		ft_exit("Error :\n InValid Char In Map\n", cub, 1);
	if (check_rest(map))
		ft_exit(CONT_ERR, cub, 1);
}

void	check_helper(t_cub *cub)
{
	if (check_line(cub, &cub->map, cub->map.line))
	{
		free_line(&cub->map.line);
		ft_exit(MAP_ERR, cub, 1);
	}
}

void	read_map(t_cub *cub)
{
	int	i;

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
		check_helper(cub);
		(1) && (free_line(&cub->map.line), i++);
	}
	if (i != 6)
	{
		free_line(&cub->map.line);
		ft_exit("Map :Not Valid (Texutre || Color) Pro\n", cub, 1);
	}
	comp_read(cub, &cub->map);
}
