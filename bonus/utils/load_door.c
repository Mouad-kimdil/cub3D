/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_door.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hamza <hamza@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:03:25 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 16:52:46 by hamza            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	load_door(t_cub *cub, int i, int j)
{
	t_doors	*new;

	new = lst_new_door(NULL, j, i, SLIDE_UP);
	new->s = 0;
	new->door = mlx_load_png(cub->doors_path[(i + j) % 5]);
	if (!new->door)
		ft_error(cub, 1);
	cub->doors = lst_add_door(&cub->doors, new);
}

void	load_hidden_door(t_cub *cub, int i, int j)
{
	t_doors	*new;

	new = lst_new_door(NULL, j, i, HIDDEN);
	new->s = 0;
	new->door = cub->close_hidden_png;
	if (!new->door)
		ft_error(cub, 1);
	cub->doors = lst_add_door(&cub->doors, new);
}

void	load_enemie(t_cub *cub, int i, int j, int *num)
{
	t_doors	*new;

	new = lst_new_door(NULL, j, i, SPRITE);
	if (!new->door)
		ft_exit(MALLOC_FAILURE, cub, 1);
	new->s = 0;
	new->sprite.text = mlx_load_png(cub->sprite_path[get_random_value()]);
	new->sprite.health = 5;
	new->sprite.check = 0;
	new->sprite.num = *num;
	if (!new->sprite.text)
		ft_error(cub, 1);
	cub->doors = lst_add_door(&cub->doors, new);
	(*num)++;
}
