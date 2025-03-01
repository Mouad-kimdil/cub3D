/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arr_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:04:49 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:16:34 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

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

	i = 0;
	len = arr_len(arr);
	new_arr = malloc(sizeof(char *) * (len + 2));
	if (!new_arr)
		return (NULL);
	while (arr && arr[i])
	{
		new_arr[i] = ft_strdup(arr[i]);
		i++;
	}
	string_free(arr);
	if (str)
		new_arr[i++] = ft_strdup(str);
	new_arr[i] = NULL;
	return (new_arr);
}
