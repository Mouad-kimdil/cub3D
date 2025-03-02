/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/28 00:43:16 by hel-asli          #+#    #+#             */
/*   Updated: 2025/03/02 00:39:53 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

int	check_extension(char *file, char *end)
{
	char	*ext;

	ext = ft_strrchr(file, '.');
	if (!ft_strcmp(file, end) || !ext || ft_strcmp(ext, end))
		return (1);
	return (0);
}

void	basic_parse(t_cub *cub, int ac, char **av)
{
	if (WIDTH < 0 || HEIGHT < 0)
		err_exit("Error: size of the window must be positive");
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

char	*rm_new_line(t_cub *cub, char *str)
{
	char	**sp;
	char	*ptr;

	sp = ft_split(str);
	if (!sp)
		ft_exit(MALLOC_FAILURE, cub, 1);
	if (arr_len(sp) == 3 && sp[2][0] == '\n')
	{
		free(sp[2]);
		sp[2] = NULL;
	}
	if (arr_len(sp) != 2)
	{
		string_free(sp);
		ft_exit(TEXT_ERR_MSG, cub, 1);
	}
	ptr = ft_strdup(sp[1]);
	if (ptr && ptr[ft_strlen(ptr) - 1] == '\n')
		ptr[ft_strlen(ptr) - 1] = '\0';
	string_free(sp);
	return (ptr);
}

int	empty_line(char *line)
{
	size_t	i;

	i = 0;
	while (line[i])
	{
		if (line[i] != 32 && line[i] != '\t' && line[i] != '\n')
			return (0);
		i++;
	}
	return (1);
}

int	only_digit(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (!(str[i] >= '0' && str[i] <= '9'))
			return (0);
		i++;
	}
	return (1);
}
