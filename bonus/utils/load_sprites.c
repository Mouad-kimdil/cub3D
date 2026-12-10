/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_sprites.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:03:22 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:20:03 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

static void	load_frames(t_cub *cub, mlx_texture_t **frames, char **paths,
		int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		frames[i] = load_overlay(paths[i]);
		if (!frames[i])
			ft_error(cub, 0);
		pthread_mutex_lock(&cub->game.load_mutex);
		cub->game.loaded++;
		pthread_mutex_unlock(&cub->game.load_mutex);
		i++;
	}
}

static void	run_job(t_cub *cub, int id)
{
	if (id == 0)
		load_frames(cub, cub->weapon[0].frames, cub->weapon[0].path,
			cub->weapon[0].num_of_frames);
	else if (id == 1)
	{
		load_frames(cub, cub->weapon[1].frames, cub->weapon[1].path,
			cub->weapon[1].num_of_frames);
		load_frames(cub, cub->move[0].frames, cub->move[0].path,
			cub->move[0].num_of_frames);
		load_frames(cub, cub->move[1].frames, cub->move[1].path,
			cub->move[1].num_of_frames);
	}
	else if (id == 2)
	{
		load_frames(cub, cub->reload.frames, cub->reload.path,
			cub->reload.num_of_frames);
		load_frames(cub, cub->shot[1].frames, cub->shot[1].path,
			cub->shot[1].num_of_frames);
	}
	else
		load_frames(cub, cub->shot[0].frames, cub->shot[0].path,
			cub->shot[0].num_of_frames);
}

void	*loader_routine(void *arg)
{
	t_loader	*l;

	l = (t_loader *)arg;
	run_job(l->cub, l->id);
	pthread_mutex_lock(&l->cub->game.load_mutex);
	l->cub->game.done++;
	if (l->cub->game.done == NUM_LOADERS)
		l->cub->game.loading_complete = 1;
	pthread_mutex_unlock(&l->cub->game.load_mutex);
	return (NULL);
}

int	total_frames(t_cub *cub)
{
	return (cub->weapon[0].num_of_frames + cub->weapon[1].num_of_frames
		+ cub->move[0].num_of_frames + cub->move[1].num_of_frames
		+ cub->reload.num_of_frames + cub->shot[0].num_of_frames
		+ cub->shot[1].num_of_frames);
}
