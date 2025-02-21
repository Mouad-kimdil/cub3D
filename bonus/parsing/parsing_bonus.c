/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/09 17:39:40 by hel-asli          #+#    #+#             */
/*   Updated: 2025/01/31 20:38:26 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	set_info_helper(char *value, t_cub *cub, char *key)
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
		cub->textures.ceil.path = value;
	else if (!ft_strncmp(key, "C", 2))
		cub->textures.floor.path = value;
}

int	set_info(char **key, char *line, t_cub * cub)
{
	char	*text;

	text = rm_new_line(cub, line); 
	if (!text)
		ft_exit("Error\n", cub, 1);
	if (check_extension(text, ".png"))
		return (free(text), 0);
	set_info_helper(text, cub, *key);
	*key = "";
	return (1);
}
