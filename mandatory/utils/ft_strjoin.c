/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/24 20:14:01 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/24 20:17:02 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D.h"

int	space_count(char *str)
{
	int	i;

	i = 0;
	while (str[i] && ft_is_space(str[i]))
		i++;
	return (i);
}

int	is_player(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'N');
}

int	is_valid_map(t_map *map)
{
	// Always return values instead of in memory mutation.
	normalise_map(map);
	if (is_valid_helper(map))
		return (1);
	return (0);
}

int	longest_len(char **map)
{
	int	i;
	int	l;
	int	m;

	i = 0;
	l = 0;
	m = 0;
	while (map[i])
	{
		l = ft_strlen(map[i]);
		if (l > m)
			m = l;
		i++;
	}
	return (m);
}

int	count_char(char *str)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (str[i])
	{
		if (str[i] == 'N' || str[i] == 'S' || str[i] == 'E' || str[i] == 'W')
			j++;
		i++;
	}
	return (j);
}
