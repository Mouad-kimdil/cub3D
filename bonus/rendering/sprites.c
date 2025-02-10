/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprites.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/31 19:08:53 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/07 17:14:28 by mkimdil          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void draw_crosshair(t_cub *cub)
{
    int size = 5;
    int thickness = 3;
    int center_x = WIDTH / 2;
    int center_y = HEIGHT / 2;

    for (int x = -thickness / 2; x <= thickness / 2; x++)
        for (int y = -size; y <= size; y++)
            mlx_put_pixel(cub->img, center_x + x, center_y + y, 0xFFFFFFFF);
    for (int y = -thickness / 2; y <= thickness / 2; y++)
        for (int x = -size; x <= size; x++)
            mlx_put_pixel(cub->img, center_x + x, center_y + y, 0xFFFFFFFF);
}

void	update_sprite_animation_v3(t_cub *cub, double delta_time)
{
	cub->weapon[cub->sp - 1].frame_timer += delta_time;
	if (cub->weapon[cub->sp - 1].frame_timer >= FRAME_DURATION)
	{
		cub->weapon[cub->sp - 1].frame_timer = 0;
		cub->weapon[cub->sp - 1].current_frame = (cub->weapon[cub->sp - 1].current_frame + 1) % cub->weapon[cub->sp - 1].num_of_frames;
		cub->weapon[cub->sp - 1].tex = cub->weapon[cub->sp - 1].frames[cub->weapon[cub->sp - 1].current_frame];
		if ((cub->weapon[cub->sp - 1].num_of_frames - 1) == cub->weapon[cub->sp - 1].current_frame)
			cub->hands[cub->sp - 1].tr = 0;
	}
}

void	render_weapon(t_cub *cub)
{
	static double	last_time = 0;
	double	current_time = mlx_get_time();
	double	delta_time = current_time - last_time;
	last_time = current_time;
	update_sprite_animation_v3(cub, delta_time);
	for (int x = 0; x < WIDTH; x++)
    {
        cub->weapon[cub->sp - 1].element.tex_x = (int)((float)x * cub->weapon[cub->sp - 1].tex->width / WIDTH);
        if (x > 0 && x < WIDTH)
        {
            for (int y = 0; y < HEIGHT; y++)
            {
                cub->weapon[cub->sp - 1].element.tex_y = (int)((float)y * cub->weapon[cub->sp - 1].tex->height / HEIGHT);
                if (cub->weapon[cub->sp - 1].element.tex_y >= 0 && (uint32_t)cub->weapon[cub->sp - 1].element.tex_y < cub->weapon[cub->sp - 1].tex->height
                    && cub->weapon[cub->sp - 1].element.tex_x >= 0 && (uint32_t)cub->weapon[cub->sp - 1].element.tex_x < cub->weapon[cub->sp - 1].tex->width)
                {
                    cub->weapon[cub->sp - 1].element.colors.pixel = &cub->weapon[cub->sp - 1].tex->pixels[
                        (cub->weapon[cub->sp - 1].element.tex_y * cub->weapon[cub->sp - 1].tex->width + cub->weapon[cub->sp - 1].element.tex_x) * 4
                    ];
                    cub->weapon[cub->sp - 1].element.colors.red = cub->weapon[cub->sp - 1].element.colors.pixel[0];
                    cub->weapon[cub->sp - 1].element.colors.green = cub->weapon[cub->sp - 1].element.colors.pixel[1];
                    cub->weapon[cub->sp - 1].element.colors.blue = cub->weapon[cub->sp - 1].element.colors.pixel[2];
                    cub->weapon[cub->sp - 1].element.colors.alpha = cub->weapon[cub->sp - 1].element.colors.pixel[3];
					cub->weapon[cub->sp - 1].element.color = (cub->weapon[cub->sp - 1].element.colors.red << 24) |
									(cub->weapon[cub->sp - 1].element.colors.green << 16) |
									(cub->weapon[cub->sp - 1].element.colors.blue << 8) |
									cub->weapon[cub->sp - 1].element.colors.alpha;
                    if (!(cub->weapon[cub->sp - 1].element.color == 0x0) && cub->weapon[cub->sp - 1].element.colors.alpha > 10)
                        mlx_put_pixel(cub->img, x, y, cub->weapon[cub->sp - 1].element.color);
                }
            }
        }
    }
}

void	render_hands(t_cub *cub)
{
	for (int x = 0; x < WIDTH; x++)
    {
        cub->hands[cub->sp - 1].element.tex_x = (int)((float)x * cub->hands[cub->sp - 1].tex->width / WIDTH);
        if (x > 0 && x < WIDTH)
        {
            for (int y = 0; y < HEIGHT; y++)
            {
                cub->hands[cub->sp - 1].element.tex_y = (int)((float)y * cub->hands[cub->sp - 1].tex->height / HEIGHT);
                if (cub->hands[cub->sp - 1].element.tex_y >= 0 && (uint32_t)cub->hands[cub->sp - 1].element.tex_y < cub->hands[cub->sp - 1].tex->height
                    && cub->hands[cub->sp - 1].element.tex_x >= 0 && (uint32_t)cub->hands[cub->sp - 1].element.tex_x < cub->hands[cub->sp - 1].tex->width)
                {
                    cub->hands[cub->sp - 1].element.colors.pixel = &cub->hands[cub->sp - 1].tex->pixels[
                        (cub->hands[cub->sp - 1].element.tex_y * cub->hands[cub->sp - 1].tex->width + cub->hands[cub->sp - 1].element.tex_x) * 4
                    ];
                    cub->hands[cub->sp - 1].element.colors.red = cub->hands[cub->sp - 1].element.colors.pixel[0];
                    cub->hands[cub->sp - 1].element.colors.green = cub->hands[cub->sp - 1].element.colors.pixel[1];
                    cub->hands[cub->sp - 1].element.colors.blue = cub->hands[cub->sp - 1].element.colors.pixel[2];
                    cub->hands[cub->sp - 1].element.colors.alpha = cub->hands[cub->sp - 1].element.colors.pixel[3];
                    cub->hands[cub->sp - 1].element.color = (cub->hands[cub->sp - 1].element.colors.red << 24) |
                                   (cub->hands[cub->sp - 1].element.colors.green << 16) |
                                   (cub->hands[cub->sp - 1].element.colors.blue << 8) |
                                   cub->hands[cub->sp - 1].element.colors.alpha;
                    if (!(cub->hands[cub->sp - 1].element.color == 0x0) && cub->hands[cub->sp - 1].element.colors.alpha > 10)
                        mlx_put_pixel(cub->img, x, y, cub->hands[cub->sp - 1].element.color);
                }
            }
        }
    }
}

void	update_move_animation(t_cub *cub)
{
	cub->move[cub->val].current_frame = (cub->move[cub->val].current_frame + 1) % cub->move[cub->val].num_of_frames;
	cub->move[cub->val].tex = cub->move[cub->val].frames[cub->move[cub->val].current_frame];
	if ((cub->move[cub->val].num_of_frames - 1) == cub->move[cub->val].current_frame)
		cub->move[cub->val].tr = 0;
}

void	update_move_animation_v4(t_cub *cub)
{
	cub->shot[cub->sp - 1].current_frame = (cub->shot[cub->sp - 1].current_frame + 1) % cub->shot[cub->sp - 1].num_of_frames;
	cub->shot[cub->sp - 1].tex = cub->shot[cub->sp - 1].frames[cub->shot[cub->sp - 1].current_frame];
	if ((cub->shot[cub->sp - 1].num_of_frames - 1) == cub->shot[cub->sp - 1].current_frame)
	{
		if (cub->sp == 2)
			cub->reload.reload--;
		cub->shot[cub->sp - 1].check = 0;
		if (cub->ray.check == 1 && cub->sp == 2 && cub->ray.health > 0)
			cub->ray.health--;
	}
}

void	render_shot(t_cub *cub)
{
	update_move_animation_v4(cub);
	for (int x = 0; x < WIDTH; x++)
    {
        cub->shot[cub->sp - 1].element.tex_x = (int)((float)x * cub->shot[cub->sp - 1].tex->width / WIDTH);
        if (x > 0 && x < WIDTH)
        {
            for (int y = 0; y < HEIGHT; y++)
            {
                cub->shot[cub->sp - 1].element.tex_y = (int)((float)y * cub->shot[cub->sp - 1].tex->height / HEIGHT);
                if (cub->shot[cub->sp - 1].element.tex_y >= 0 && (uint32_t)cub->shot[cub->sp - 1].element.tex_y < cub->shot[cub->sp - 1].tex->height
                    && cub->shot[cub->sp - 1].element.tex_x >= 0 && (uint32_t)cub->shot[cub->sp - 1].element.tex_x < cub->shot[cub->sp - 1].tex->width)
                {
                    cub->shot[cub->sp - 1].element.colors.pixel = &cub->shot[cub->sp - 1].tex->pixels[
                        (cub->shot[cub->sp - 1].element.tex_y * cub->shot[cub->sp - 1].tex->width + cub->shot[cub->sp - 1].element.tex_x) * 4
                    ];
                    cub->shot[cub->sp - 1].element.colors.red = cub->shot[cub->sp - 1].element.colors.pixel[0];
                    cub->shot[cub->sp - 1].element.colors.green = cub->shot[cub->sp - 1].element.colors.pixel[1];
                    cub->shot[cub->sp - 1].element.colors.blue = cub->shot[cub->sp - 1].element.colors.pixel[2];
                    cub->shot[cub->sp - 1].element.colors.alpha = cub->shot[cub->sp - 1].element.colors.pixel[3];
					cub->shot[cub->sp - 1].element.color = (cub->shot[cub->sp - 1].element.colors.red << 24) |
									(cub->shot[cub->sp - 1].element.colors.green << 16) |
									(cub->shot[cub->sp - 1].element.colors.blue << 8) |
									cub->shot[cub->sp - 1].element.colors.alpha;
                    if (!(cub->shot[cub->sp - 1].element.color == 0x0) && cub->shot[cub->sp - 1].element.colors.alpha > 10)
                        mlx_put_pixel(cub->img, x, y, cub->shot[cub->sp - 1].element.color);
                }
            }
        }
    }
}

void	update_move_animation_v5(t_cub *cub)
{
	cub->reload.current_frame = (cub->reload.current_frame + 1) % cub->reload.num_of_frames;
	cub->reload.tex = cub->reload.frames[cub->reload.current_frame];
	if ((cub->reload.num_of_frames - 1) == cub->reload.current_frame)
		cub->reload.check = 0;
}

void	reload_weapon(t_cub *cub)
{
	update_move_animation_v5(cub);
	for (int x = 0; x < WIDTH; x++)
    {
        cub->reload.element.tex_x = (int)((float)x * cub->reload.tex->width / WIDTH);
        if (x > 0 && x < WIDTH)
        {
            for (int y = 0; y < HEIGHT; y++)
            {
                cub->reload.element.tex_y = (int)((float)y * cub->reload.tex->height / HEIGHT);
                if (cub->reload.element.tex_y >= 0 && (uint32_t)cub->reload.element.tex_y < cub->reload.tex->height
                    && cub->reload.element.tex_x >= 0 && (uint32_t)cub->reload.element.tex_x < cub->reload.tex->width)
                {
                    cub->reload.element.colors.pixel = &cub->reload.tex->pixels[
                        (cub->reload.element.tex_y * cub->reload.tex->width + cub->reload.element.tex_x) * 4
                    ];
                    cub->reload.element.colors.red = cub->reload.element.colors.pixel[0];
                    cub->reload.element.colors.green = cub->reload.element.colors.pixel[1];
                    cub->reload.element.colors.blue = cub->reload.element.colors.pixel[2];
                    cub->reload.element.colors.alpha = cub->reload.element.colors.pixel[3];
					cub->reload.element.color = (cub->reload.element.colors.red << 24) |
									(cub->reload.element.colors.green << 16) |
									(cub->reload.element.colors.blue << 8) |
									cub->reload.element.colors.alpha;
                    if (!(cub->reload.element.color == 0x0) && cub->reload.element.colors.alpha > 10)
                        mlx_put_pixel(cub->img, x, y, cub->reload.element.color);
                }
            }
        }
    }
}

void	render_move(t_cub *cub)
{
	update_move_animation(cub);
	for (int x = 0; x < WIDTH; x++)
    {
        cub->move[cub->val].element.tex_x = (int)((float)x * cub->move[cub->val].tex->width / WIDTH);
        if (x > 0 && x < WIDTH)
        {
            for (int y = 0; y < HEIGHT; y++)
            {
                cub->move[cub->val].element.tex_y = (int)((float)y * cub->move[cub->val].tex->height / HEIGHT);
                if (cub->move[cub->val].element.tex_y >= 0 && (uint32_t)cub->move[cub->val].element.tex_y < cub->move[cub->val].tex->height
                    && cub->move[cub->val].element.tex_x >= 0 && (uint32_t)cub->move[cub->val].element.tex_x < cub->move[cub->val].tex->width)
                {
                    cub->move[cub->val].element.colors.pixel = &cub->move[cub->val].tex->pixels[
                        (cub->move[cub->val].element.tex_y * cub->move[cub->val].tex->width + cub->move[cub->val].element.tex_x) * 4
                    ];
                    cub->move[cub->val].element.colors.red = cub->move[cub->val].element.colors.pixel[0];
                    cub->move[cub->val].element.colors.green = cub->move[cub->val].element.colors.pixel[1];
                    cub->move[cub->val].element.colors.blue = cub->move[cub->val].element.colors.pixel[2];
                    cub->move[cub->val].element.colors.alpha = cub->move[cub->val].element.colors.pixel[3];
					cub->move[cub->val].element.color = (cub->move[cub->val].element.colors.red << 24) |
									(cub->move[cub->val].element.colors.green << 16) |
									(cub->move[cub->val].element.colors.blue << 8) |
									cub->move[cub->val].element.colors.alpha;
                    if (!(cub->move[cub->val].element.color == 0x0) && cub->move[cub->val].element.colors.alpha > 10)
                        mlx_put_pixel(cub->img, x, y, cub->move[cub->val].element.color);
                }
            }
        }
    }
}

void render_sprites(t_cub *cub)
{
	int stripe;
	int y;

	if (cub->ray.health > 0)
	{

		cub->vars.sprite_x = cub->sprite.x - cub->player.pos.x;
		cub->vars.sprite_y = cub->sprite.y - cub->player.pos.y;
		cub->vars.inv_matrix = 1.0 / ((cub->player.plan.x * cub->player.dir.y) - (cub->player.dir.x * cub->player.plan.y));
		cub->vars.transform_x = cub->vars.inv_matrix * (cub->player.dir.y * cub->vars.sprite_x - cub->player.dir.x * cub->vars.sprite_y);
		cub->vars.transform_y = cub->vars.inv_matrix * (-cub->player.plan.y * cub->vars.sprite_x + cub->player.plan.x * cub->vars.sprite_y);
		cub->vars.sprite_screen_x = (int)(WIDTH / 2) * (1 + cub->vars.transform_x / cub->vars.transform_y);
		cub->vars.sprite_height = abs((int)((HEIGHT / cub->vars.transform_y)));
		cub->vars.draw_start_y = -cub->vars.sprite_height / 2 + HEIGHT / 2;
		if (cub->vars.draw_start_y < 0)
			cub->vars.draw_start_y = 0;
		cub->vars.draw_end_y = cub->vars.sprite_height / 2 + HEIGHT / 2;
		if (cub->vars.draw_end_y >= HEIGHT)
			cub->vars.draw_end_y = HEIGHT - 1;
		cub->vars.sprite_width = abs((int)((HEIGHT / cub->vars.transform_y)));
		cub->vars.draw_start_x = -cub->vars.sprite_width / 2 + cub->vars.sprite_screen_x;
		if (cub->vars.draw_start_x < 0)
			cub->vars.draw_start_x = 0;
		cub->vars.draw_end_x = cub->vars.sprite_width / 2 + cub->vars.sprite_screen_x;
		if (cub->vars.draw_end_x >= WIDTH)
			cub->vars.draw_end_x = WIDTH - 1;
		stripe = cub->vars.draw_start_x;
		while (stripe < cub->vars.draw_end_x)
		{
			cub->vars.element.tex_x = (int)(256 * ((stripe - (-cub->vars.sprite_width / 2 + cub->vars.sprite_screen_x)) * cub->sprite.text->width / cub->vars.sprite_width) / 256);
			if (cub->vars.transform_y > 0 && stripe > 0 && stripe < WIDTH && cub->vars.transform_y < cub->raycast.zBuffer[stripe])
			{
				y = cub->vars.draw_start_y;
				while (y < cub->vars.draw_end_y)
				{
					cub->vars.element.d = (y) * 256 - HEIGHT * 128 + cub->vars.sprite_height * 128;
					cub->vars.element.tex_y = ((cub->vars.element.d * cub->sprite.text->height) / cub->vars.sprite_height) / 256;
					if (cub->vars.element.tex_y < 0)
						cub->vars.element.tex_y += cub->sprite.text->height;
					if (cub->vars.element.tex_y >= 0 && (uint32_t)cub->vars.element.tex_y < cub->sprite.text->height
						&& cub->vars.element.tex_x >= 0 && (uint32_t)cub->vars.element.tex_x < cub->sprite.text->width)
					{
						cub->vars.element.colors.pixel = &cub->sprite.text->pixels[(cub->vars.element.tex_y * cub->sprite.text->width + cub->vars.element.tex_x) * 4];
						cub->vars.element.colors.red = cub->vars.element.colors.pixel[0];
						cub->vars.element.colors.green = cub->vars.element.colors.pixel[1];
						cub->vars.element.colors.blue = cub->vars.element.colors.pixel[2];
						cub->vars.element.colors.alpha = cub->vars.element.colors.pixel[3];
						if (!(cub->vars.element.colors.green >= 200) || cub->vars.element.colors.alpha == 0)
						{
							double  d = sqrt((cub->vars.sprite_x * cub->vars.sprite_x) + (cub->vars.sprite_y * cub->vars.sprite_y));
							cub->vars.element.color = get_color_fog(cub->vars.element.colors.pixel, d);
							mlx_put_pixel(cub->img, stripe, y, cub->vars.element.color);
						}
					}
					y++;
				}
			}
			stripe++;
		}
	}
	if (cub->reload.check == 1)
		reload_weapon(cub);
	else if (cub->shot[cub->sp - 1].check == 1)
		render_shot(cub);
	else if (cub->move[cub->val].tr == 1)
		render_move(cub);
	else if (cub->hands[cub->sp - 1].tr == 0)
		render_hands(cub);
	else if (cub->hands[cub->sp - 1].tr == 1)
		render_weapon(cub);
}

void	init_path_v2(t_cub *cub, char *path, int count, int j)
{
	int		i;
	char	*temp;
	char	*temp2;

	i = 1;
	while (i <= count)
	{
		temp = ft_itoa(i);
		temp2 = ft_strjoin_v2(temp, ".png");
		cub->move[j].path[i - 1] = ft_strjoin_v2(path, temp2);
		free(temp);
		free(temp2);
		i++;
	}
}

void	init_sptite_v2(t_cub *cub)
{
	cub->sprite.path = ft_strdup("assets/textures/omen/omen.png");
	cub->game.path = ft_strdup("assets/textures/loading_screen/loading_screen.png");
	init_path_v2(cub, "assets/textures/knife_move1/knife_move1_", 21, 0);
	cub->move[0].current_frame = 0;
	cub->move[0].num_of_frames = 21;
	cub->move[0].tr = 0;
	cub->val = -1;
	init_path_v2(cub, "assets/textures/pistol_move1/pistol_move1_", 17, 1);
	cub->move[1].current_frame = 0;
	cub->move[1].num_of_frames = 17;
	cub->move[1].tr = 0;
	init_path_v2(cub, "assets/textures/vandal_move1/vandal_move1_", 15, 2);
	cub->move[2].current_frame = 0;
	cub->move[2].num_of_frames = 15;
	cub->move[2].tr = 0;
	cub->check = 0;
}

void	init_path_v1(t_cub *cub, char *path, int count, int j)
{
	int		i;
	char	*temp;
	char	*temp2;

	i = 1;
	while (i <= count)
	{
		temp = ft_itoa(i);
		temp2 = ft_strjoin_v2(temp, ".png");
		cub->weapon[j].path[i - 1] = ft_strjoin_v2(path, temp2);
		free(temp);
		free(temp2);
		i++;
	}
}

void	init_path_v3(t_cub *cub, char *path, int count, int j)
{
	int		i;
	char	*temp;
	char	*temp2;

	i = 0;
	while (i < count)
	{
		temp = ft_itoa(i + 1);
		temp2 = ft_strjoin_v2(temp, ".png");
		cub->shot[j].path[i] = ft_strjoin_v2(path, temp2);
		free(temp);
		free(temp2);
		i++;
	}
}

void	init_path_v4(t_cub *cub, char *path, int count)
{
	int		i;
	char	*temp;
	char	*temp2;

	i = 0;
	while (i < count)
	{
		temp = ft_itoa(i + 1);
		temp2 = ft_strjoin_v2(temp, ".png");
		cub->reload.path[i] = ft_strjoin_v2(path, temp2);
		free(temp);
		free(temp2);
		i++;
	}
}

void	init_sprite_v3(t_cub *cub)
{
	init_path_v3(cub, "assets/textures/knife_shot/knife_shot", 37, 0);
	cub->shot[0].current_frame = 0;
	cub->shot[0].num_of_frames = 37;
	cub->shot[0].check = 0;
	init_path_v3(cub, "assets/textures/pistol_shot/pistol_shot_", 8, 1);
	cub->shot[1].current_frame = 0;
	cub->shot[1].num_of_frames = 8;
	cub->shot[1].check = 0;
	init_path_v4(cub, "assets/textures/pistol_reload/pistol_reload_", 37);
	cub->reload.current_frame = 0;
	cub->reload.num_of_frames = 37;
	cub->reload.check = 0;
	cub->reload.reload = 18;
	cub->ray.health = 5;
}

void	init_sprite_v1(t_cub *cub)
{
	init_path_v1(cub, "assets/textures/knife_move/knife_move", 79, 0);
	cub->weapon[0].current_frame = 0;
	cub->weapon[0].frame_timer = 0;
	cub->weapon[0].num_of_frames = 79;
	cub->hands[0].path = ft_strdup("assets/textures/knife/knife.png");
	cub->hands[0].tr = 0;
	cub->sp = 1;
	init_path_v1(cub, "assets/textures/pistol_move/pistol_move_", 30, 1);
	cub->weapon[1].current_frame = 0;
	cub->weapon[1].frame_timer = 0;
	cub->weapon[1].num_of_frames = 30;
	cub->hands[1].path = ft_strdup("assets/textures/pistol/pistol.png");
	cub->hands[1].tr = 0;
	init_path_v1(cub, "assets/textures/vandal_move/vandal_move_", 38, 2);
	cub->weapon[2].current_frame = 0;
	cub->weapon[2].num_of_frames = 38;
	cub->weapon[2].frame_timer = 0;
	cub->hands[2].path = ft_strdup("assets/textures/vandal/vandal.png");
	cub->hands[2].tr = 0;
}
