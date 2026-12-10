/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_door.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/24 01:03:07 by hel-asli          #+#    #+#             */
/*   Updated: 2025/02/24 01:03:11 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	load_door(t_cub *cub, int i, int j)
{
	t_doors	*new;

	new = lst_new_door(j, i, SLIDE_UP);
	if (!new)
		ft_exit(MALLOC_FAILURE, cub, 1);
	cub->doors = lst_add_door(&cub->doors, new);
	new->door = mlx_load_png(cub->doors_path[(i + j) % 5]);
	if (!new->door)
		ft_error(cub, 1);
	transpose_texture(cub, new->door);
}

void	load_hidden_door(t_cub *cub, int i, int j)
{
	t_doors	*new;

	new = lst_new_door(j, i, HIDDEN);
	if (!new)
		ft_exit(MALLOC_FAILURE, cub, 1);
	cub->doors = lst_add_door(&cub->doors, new);
	new->door = cub->close_hidden_png;
}

void	load_enemie(t_cub *cub, int i, int j, int *num)
{
	t_doors	*new;

	new = lst_new_door(j, i, SPRITE);
	if (!new)
		ft_exit(MALLOC_FAILURE, cub, 1);
	cub->doors = lst_add_door(&cub->doors, new);
	new->sprite.text = cub->enemy_tex[rand() % ENEMY_TEXTURES];
	new->sprite.spawn.x = j + 0.5;
	new->sprite.spawn.y = i + 0.5;
	new->sprite.pos = new->sprite.spawn;
	new->sprite.num = *num;
	setup_enemy_kind(cub, &new->sprite);
	new->sprite.bob = *num;
	cub->map.map[i][j] = '0';
	(*num)++;
}
