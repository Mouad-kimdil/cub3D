/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stage.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 22:00:00 by mkimdil           #+#    #+#             */
/*   Updated: 2026/12/10 22:00:00 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

char	*stage_name(int i)
{
	if (i == 0)
		return ("first_level.cub");
	if (i == 1)
		return ("second_level.cub");
	if (i == 2)
		return ("third_level.cub");
	if (i == 3)
		return ("fourth_level.cub");
	if (i == 4)
		return ("fifth_level.cub");
	return (NULL);
}

int	find_stage(char *path)
{
	char	*base;
	int		i;

	base = ft_strrchr(path, '/');
	if (base)
		base++;
	else
		base = path;
	i = 0;
	while (i < STAGE_COUNT)
	{
		if (!ft_strcmp(base, stage_name(i)))
			return (i);
		i++;
	}
	return (-1);
}

char	*stage_path(t_cub *cub, int idx)
{
	char	*slash;
	char	*dir;
	char	*path;
	int		len;

	slash = ft_strrchr(cub->map_path, '/');
	len = 0;
	if (slash)
		len = slash - cub->map_path + 1;
	dir = malloc(len + 1);
	if (!dir)
		return (NULL);
	str_copy(dir, cub->map_path, len + 1);
	path = ft_strjoin_v2(dir, stage_name(idx));
	free(dir);
	return (path);
}

void	unload_stage(t_cub *cub)
{
	t_doors	*d;

	d = cub->doors;
	while (d)
	{
		if (d->type == SLIDE_UP && d->door)
			mlx_delete_texture(d->door);
		d = d->next;
	}
	doors_clear(cub->doors);
	cub->doors = NULL;
	string_free(cub->map.map);
	string_free(cub->map.dup);
	free_line(&cub->map.line);
	if (cub->map.fd >= 0)
		close(cub->map.fd);
	clean_texture(cub);
	ft_memset(&cub->textures, 0, sizeof(t_textures));
	ft_memset(&cub->map, 0, sizeof(t_map));
	cub->map.fd = -1;
}

void	go_to_stage(t_cub *cub, int idx)
{
	char	*path;

	path = stage_path(cub, idx);
	if (!path)
		ft_exit(MALLOC_FAILURE, cub, 1);
	unload_stage(cub);
	cub->stage = idx;
	cub->map.fd = open(path, O_RDONLY);
	free(path);
	if (cub->map.fd < 0)
		ft_exit(OPEN_MSG, cub, 1);
	init_info(cub->map.ids);
	read_map(cub);
	parse_map_content(cub);
	find_player(cub);
	load_stage_textures(cub);
	build_doors(cub);
	init_stage_world(cub);
	reset_game(cub);
}
