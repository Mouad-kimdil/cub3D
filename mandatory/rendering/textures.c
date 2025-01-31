/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/31 16:40:04 by mkimdil           #+#    #+#             */
/*   Updated: 2025/01/31 16:40:21 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "../../includes/cub3D.h"

int get_rgb(t_color *color)
{
    return (color->r << 24 | color->g << 16 | color->b << 8 | 0xFF);
}

void load_text(t_cub *cub)
{
    cub->textures.north.png_texture = mlx_load_png(cub->textures.north.path);
    cub->textures.south.png_texture = mlx_load_png(cub->textures.south.path);
    cub->textures.east.png_texture = mlx_load_png(cub->textures.east.path);
    cub->textures.west.png_texture = mlx_load_png(cub->textures.west.path);
    if (!cub->textures.north.png_texture || !cub->textures.south.png_texture || !cub->textures.east.png_texture || !cub->textures.west.png_texture)
        ft_error(cub, 1);
    cub->ceil_color = get_rgb(&cub->map.ceil); 
    cub->floor_color = get_rgb(&cub->map.floor); 
}

void clean_text(t_cub *cub)
{
    mlx_delete_texture(cub->textures.east.png_texture);
    mlx_delete_texture(cub->textures.west.png_texture);
    mlx_delete_texture(cub->textures.north.png_texture);
    mlx_delete_texture(cub->textures.south.png_texture);
}
