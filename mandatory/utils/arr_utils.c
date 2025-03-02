/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arr_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/24 20:18:12 by hel-asli          #+#    #+#             */
/*   Updated: 2025/03/02 00:20:10 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D.h"

int	arr_len(char **arr)
{
	int	i;

	i = 0;
	if (!arr)
		return (0);
	while (arr[i])
		i++;
	return (i);
}

char	**add_arr(char **arr, char *str)
{
	char	**new_arr;
	int		len;
	int		i;

	len = arr_len(arr);
	i = 0;
	new_arr = malloc(sizeof(char *) * (len + 2));
	if (!new_arr)
		return (NULL);
	while (arr && arr[i])
	{
		new_arr[i] = ft_strdup(arr[i]);
		i++;
	}
	arr_free(arr);
	if (str)
		new_arr[i++] = ft_strdup(str);
	new_arr[i] = NULL;
	return (new_arr);
}

void	normalise_map(t_map *map)
{
	int		i;
	int		l;
	char	*tmp;

	i = 0;
	l = longest_len(map->dup);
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

int	ft_cond(char **map, int i, int j)
{
	if (i > 0 && (map[i - 1][j] == '*' || map[i - 1][j] == 'B'))
		return (1);
	if (j > 0 && (map[i][j - 1] == '*' || map[i][j - 1] == 'B'))
		return (1);
	if (map[i][j + 1] == '*' || map[i][j + 1] == 'B')
		return (1);
	if (map[i + 1] && (map[i + 1][j] == '*' || map[i + 1][j] == 'B'))
		return (1);
	return (0);
}

int	player_check(char **map, int i, int j)
{
	if (i > 0 && (map[i - 1][j] == 'B' || map[i - 1][j] == '*'))
		return (1);
	if (map[i + 1] && (map[i + 1][j] == 'B' || map[i + 1][j] == '*'))
		return (1);
	if (j > 0 && (map[i][j - 1] == 'B' || map[i][j - 1] == '*'))
		return (1);
	if (map[i][j + 1] == 'B' || map[i][j + 1] == '*')
		return (1);
	return (0);
}
