/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:02:24 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:22:10 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

int	get_rgb(t_color *color)
{
	return (color->r << 24 | color->g << 16 | color->b << 8 | 0xFF);
}

int	get_random_value(void)
{
	return ((rand() % 12) + 1);
}
