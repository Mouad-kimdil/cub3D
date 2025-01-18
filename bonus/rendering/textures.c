/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/14 11:13:41 by hel-asli          #+#    #+#             */
/*   Updated: 2025/01/14 11:13:42 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

// mlx_texture_t *texture_helper(t_cub *cub, int y)
// {
//     mlx_texture_t *t;

//     if (y )
// }

void ceil_floor_text(t_cub *cub, int ray, int f)
{
    int             y = 0;
    float           dt;
    mlx_texture_t   *text;
    t_vector        fc_vect;
    t_vect_int      text_cord;
    uint32_t        color;
    uint8_t         *pixel;
    int             end;

    if (!f)
    {
        y = 0;
        end = cub->raycast.draw_start;
        text = cub->textures.ceil.png_texture;
    }
    else
    {
        y = cub->raycast.draw_end;
        text = cub->textures.floor.png_texture;
        end = HEIGHT - 1;
    }
    while (y < end)
    {
        if (!f)
            dt = HEIGHT / (HEIGHT - 2.0 * y);
        else
            dt = HEIGHT / (2.0 * y - HEIGHT); // distance mn camera plan l floor
        fc_vect.x = cub->player.pos.x + dt * cub->raycast.ray_dir.x;
        fc_vect.y = cub->player.pos.y + dt * cub->raycast.ray_dir.y;
        text_cord.x = (int)(fc_vect.x * text->width) % text->width;
        text_cord.y = (int)(fc_vect.y * text->height) % text->height;
        if (text_cord.x >= 0 && text_cord.x < (long)text->width && text_cord.y >= 0 && (long)text_cord.y < text->height)
        {
            pixel = &text->pixels[(text_cord.y * text->width + text_cord.x) * 4];
            color = (pixel[0] << 24) | (pixel[1] << 16) | (pixel[2] << 8) | pixel[3];
            mlx_put_pixel(cub->img, ray, y, color); // todo protext put pixel
        }
        y++;
    }
}
