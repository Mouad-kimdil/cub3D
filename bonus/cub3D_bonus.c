/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:02:04 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 00:02:05 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3D_bonus.h"

mlx_texture_t	*chose_texture(t_cub *cub)
{
	mlx_texture_t *t;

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

int	main(int ac, char **av)
{
	t_cub	cub;

	srand(time(NULL));
	basic_parse(&cub, ac, av);
	read_map(&cub);
	parse_map_content(&cub);
	set_direction(&cub);
	find_player(&cub);
	initialize_sprites(&cub);
	cub.mlx = mlx_init(WIDTH, HEIGHT, "cub3D", false);
	if (!cub.mlx)
		ft_error(&cub, 1);
	cub.map.height = arr_len(cub.map.dup);
	cub.minimap = mlx_new_image(cub.mlx, 200, 200);
	if (!cub.minimap)
		ft_error(&cub, 1);
	cub.img = mlx_new_image(cub.mlx, WIDTH, HEIGHT);
	if (!cub.img)
		ft_error(&cub, 1);
	mlx_image_to_window(cub.mlx, cub.img, 0, 0);
	mlx_image_to_window(cub.mlx, cub.minimap, 5, 5);
	mlx_loop_hook(cub.mlx, hooks, &cub);
	mlx_loop(cub.mlx);
	cleanup(&cub);
}
