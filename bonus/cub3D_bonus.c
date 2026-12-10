/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:02:04 by mkimdil           #+#    #+#             */
/*   Updated: 2025/03/02 00:36:17 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3D_bonus.h"

mlx_texture_t	*chose_texture(t_cub *cub)
{
	mlx_texture_t	*t;

	t = NULL;
	if (cub->raycast.side == HIT_VER)
	{
		if (cub->raycast.ray_dir.x > 0)
			t = cub->textures.east.png_texture;
		else
			t = cub->textures.west.png_texture;
	}
	else if (cub->raycast.side == HIT_HOR)
	{
		if (cub->raycast.ray_dir.y < 0)
			t = cub->textures.north.png_texture;
		else
			t = cub->textures.south.png_texture;
	}
	return (t);
}

void	init_minimap(t_cub *cub)
{
	cub->minimap.img = mlx_new_image(cub->mlx, 200, 200);
	if (!cub->minimap.img)
		ft_error(cub, 1);
	cub->minimap.radius = cub->minimap.img->width / 2.0;
	cub->minimap.tile_size = 8;
	cub->minimap.radar_radius = cub->minimap.radius / cub->minimap.tile_size;
	cub->minimap.center.x = cub->minimap.img->width / 2.0;
	cub->minimap.center.y = cub->minimap.img->height / 2.0;
}

void	init_window(t_cub *cub)
{
	cub->mlx = mlx_init(WIDTH, HEIGHT, "cub3D", false);
	if (!cub->mlx)
		ft_error(cub, 1);
	mlx_get_monitor_size(0, &cub->wd, &cub->ht);
	if (WIDTH > cub->wd || HEIGHT > cub->ht)
		ft_exit("Error: size of the window is too large", cub, 1);
	cub->map.height = arr_len(cub->map.dup);
	init_minimap(cub);
	cub->img = mlx_new_image(cub->mlx, WIDTH, HEIGHT);
	if (!cub->img)
		ft_error(cub, 1);
	if (mlx_image_to_window(cub->mlx, cub->img, 0, 0) < 0
		|| mlx_image_to_window(cub->mlx, cub->minimap.img, 5, 5) < 0)
		ft_error(cub, 1);
}

int	main(int ac, char **av)
{
	t_cub	cub;

	srand(time(NULL));
	basic_parse(&cub, ac, av);
	cub.map_path = av[1];
	cub.stage = find_stage(av[1]);
	read_map(&cub);
	parse_map_content(&cub);
	set_direction(&cub);
	find_player(&cub);
	initialize_sprites(&cub);
	init_window(&cub);
	init_world(&cub);
	sound_init(&cub);
	mlx_loop_hook(cub.mlx, hooks, &cub);
	mlx_loop(cub.mlx);
	cleanup(&cub);
	return (0);
}
