#include "../../includes/cub3D_bonus.h"

void	render_weapon(t_cub *cub)
{
	int	x;
	int	y;

	update_weapon(cub, &x);
	while (++x < WIDTH)
	{
		cub->weapon[cub->sp - 1].elem.tex_x = (int)((float)x * cub->weapon[
				cub->sp - 1].tex->width / WIDTH);
		if (x > 0 && x < WIDTH)
		{
			y = -1;
			while (++y < HEIGHT)
			{
				cub->weapon[cub->sp - 1].elem.tex_y = (int)((float)y
						* cub->weapon[cub->sp - 1].tex->height / HEIGHT);
				if (cub->weapon[cub->sp - 1].elem.tex_y >= 0
					&& (uint32_t)cub->weapon[cub->sp - 1].elem.tex_y
					< cub->weapon[cub->sp - 1].tex->height
					&& cub->weapon[cub->sp - 1].elem.tex_x >= 0
					&& (uint32_t)cub->weapon[cub->sp - 1].elem.tex_x
					< cub->weapon[cub->sp - 1].tex->width)
					put_weapon_pixel(cub, x, y);
			}
		}
	}
}

void	render_hands(t_cub *cub)
{
	for (int x = 0; x < WIDTH; x++)
	{
		cub->hands[cub->sp - 1].elem.tex_x = (int)((float)x * cub->hands[cub->sp - 1].tex->width / WIDTH);
		if (x > 0 && x < WIDTH)
		{
			for (int y = 0; y < HEIGHT; y++)
			{
				cub->hands[cub->sp - 1].elem.tex_y = (int)((float)y * cub->hands[cub->sp - 1].tex->height / HEIGHT);
				if (cub->hands[cub->sp - 1].elem.tex_y >= 0 && (uint32_t)cub->hands[cub->sp - 1].elem.tex_y < cub->hands[cub->sp - 1].tex->height
					&& cub->hands[cub->sp - 1].elem.tex_x >= 0 && (uint32_t)cub->hands[cub->sp - 1].elem.tex_x < cub->hands[cub->sp - 1].tex->width)
				{
					cub->hands[cub->sp - 1].elem.colors.pixel = &cub->hands[cub->sp - 1].tex->pixels[
						(cub->hands[cub->sp - 1].elem.tex_y * cub->hands[cub->sp - 1].tex->width + cub->hands[cub->sp - 1].elem.tex_x) * 4
					];
					cub->hands[cub->sp - 1].elem.colors.red = cub->hands[cub->sp - 1].elem.colors.pixel[0];
					cub->hands[cub->sp - 1].elem.colors.green = cub->hands[cub->sp - 1].elem.colors.pixel[1];
					cub->hands[cub->sp - 1].elem.colors.blue = cub->hands[cub->sp - 1].elem.colors.pixel[2];
					cub->hands[cub->sp - 1].elem.colors.alpha = cub->hands[cub->sp - 1].elem.colors.pixel[3];
					cub->hands[cub->sp - 1].elem.color = (cub->hands[cub->sp - 1].elem.colors.red << 24) |
								   (cub->hands[cub->sp - 1].elem.colors.green << 16) |
								   (cub->hands[cub->sp - 1].elem.colors.blue << 8) |
								   cub->hands[cub->sp - 1].elem.colors.alpha;
					if (!(cub->hands[cub->sp - 1].elem.color == 0x0) && cub->hands[cub->sp - 1].elem.colors.alpha > 10)
						mlx_put_pixel(cub->img, x, y, cub->hands[cub->sp - 1].elem.color);
				}
			}
		}
	}
}

void	render_shot(t_cub *cub)
{
	update_shot(cub);
	for (int x = 0; x < WIDTH; x++)
	{
		cub->shot[cub->sp - 1].elem.tex_x = (int)((float)x * cub->shot[cub->sp - 1].tex->width / WIDTH);
		if (x > 0 && x < WIDTH)
		{
			for (int y = 0; y < HEIGHT; y++)
			{
				cub->shot[cub->sp - 1].elem.tex_y = (int)((float)y * cub->shot[cub->sp - 1].tex->height / HEIGHT);
				if (cub->shot[cub->sp - 1].elem.tex_y >= 0 && (uint32_t)cub->shot[cub->sp - 1].elem.tex_y < cub->shot[cub->sp - 1].tex->height
					&& cub->shot[cub->sp - 1].elem.tex_x >= 0 && (uint32_t)cub->shot[cub->sp - 1].elem.tex_x < cub->shot[cub->sp - 1].tex->width)
				{
					cub->shot[cub->sp - 1].elem.colors.pixel = &cub->shot[cub->sp - 1].tex->pixels[
						(cub->shot[cub->sp - 1].elem.tex_y * cub->shot[cub->sp - 1].tex->width + cub->shot[cub->sp - 1].elem.tex_x) * 4
					];
					cub->shot[cub->sp - 1].elem.colors.red = cub->shot[cub->sp - 1].elem.colors.pixel[0];
					cub->shot[cub->sp - 1].elem.colors.green = cub->shot[cub->sp - 1].elem.colors.pixel[1];
					cub->shot[cub->sp - 1].elem.colors.blue = cub->shot[cub->sp - 1].elem.colors.pixel[2];
					cub->shot[cub->sp - 1].elem.colors.alpha = cub->shot[cub->sp - 1].elem.colors.pixel[3];
					cub->shot[cub->sp - 1].elem.color = (cub->shot[cub->sp - 1].elem.colors.red << 24) |
									(cub->shot[cub->sp - 1].elem.colors.green << 16) |
									(cub->shot[cub->sp - 1].elem.colors.blue << 8) |
									cub->shot[cub->sp - 1].elem.colors.alpha;
					if (!(cub->shot[cub->sp - 1].elem.color == 0x0) && cub->shot[cub->sp - 1].elem.colors.alpha > 10)
						mlx_put_pixel(cub->img, x, y, cub->shot[cub->sp - 1].elem.color);
				}
			}
		}
	}
}

void	reload_weapon(t_cub *cub)
{
	update_reload(cub);
	for (int x = 0; x < WIDTH; x++)
	{
		cub->reload.elem.tex_x = (int)((float)x * cub->reload.tex->width / WIDTH);
		if (x > 0 && x < WIDTH)
		{
			for (int y = 0; y < HEIGHT; y++)
			{
				cub->reload.elem.tex_y = (int)((float)y * cub->reload.tex->height / HEIGHT);
				if (cub->reload.elem.tex_y >= 0 && (uint32_t)cub->reload.elem.tex_y < cub->reload.tex->height
					&& cub->reload.elem.tex_x >= 0 && (uint32_t)cub->reload.elem.tex_x < cub->reload.tex->width)
				{
					cub->reload.elem.colors.pixel = &cub->reload.tex->pixels[
						(cub->reload.elem.tex_y * cub->reload.tex->width + cub->reload.elem.tex_x) * 4
					];
					cub->reload.elem.colors.red = cub->reload.elem.colors.pixel[0];
					cub->reload.elem.colors.green = cub->reload.elem.colors.pixel[1];
					cub->reload.elem.colors.blue = cub->reload.elem.colors.pixel[2];
					cub->reload.elem.colors.alpha = cub->reload.elem.colors.pixel[3];
					cub->reload.elem.color = (cub->reload.elem.colors.red << 24) |
									(cub->reload.elem.colors.green << 16) |
									(cub->reload.elem.colors.blue << 8) |
									cub->reload.elem.colors.alpha;
					if (!(cub->reload.elem.color == 0x0) && cub->reload.elem.colors.alpha > 10)
						mlx_put_pixel(cub->img, x, y, cub->reload.elem.color);
				}
			}
		}
	}
}

void	render_move(t_cub *cub)
{
	update_move(cub);
	for (int x = 0; x < WIDTH; x++)
	{
		cub->move[cub->val].elem.tex_x = (int)((float)x * cub->move[cub->val].tex->width / WIDTH);
		if (x > 0 && x < WIDTH)
		{
			for (int y = 0; y < HEIGHT; y++)
			{
				cub->move[cub->val].elem.tex_y = (int)((float)y * cub->move[cub->val].tex->height / HEIGHT);
				if (cub->move[cub->val].elem.tex_y >= 0 && (uint32_t)cub->move[cub->val].elem.tex_y < cub->move[cub->val].tex->height
					&& cub->move[cub->val].elem.tex_x >= 0 && (uint32_t)cub->move[cub->val].elem.tex_x < cub->move[cub->val].tex->width)
				{
					cub->move[cub->val].elem.colors.pixel = &cub->move[cub->val].tex->pixels[
						(cub->move[cub->val].elem.tex_y * cub->move[cub->val].tex->width + cub->move[cub->val].elem.tex_x) * 4
					];
					cub->move[cub->val].elem.colors.red = cub->move[cub->val].elem.colors.pixel[0];
					cub->move[cub->val].elem.colors.green = cub->move[cub->val].elem.colors.pixel[1];
					cub->move[cub->val].elem.colors.blue = cub->move[cub->val].elem.colors.pixel[2];
					cub->move[cub->val].elem.colors.alpha = cub->move[cub->val].elem.colors.pixel[3];
					cub->move[cub->val].elem.color = (cub->move[cub->val].elem.colors.red << 24) |
									(cub->move[cub->val].elem.colors.green << 16) |
									(cub->move[cub->val].elem.colors.blue << 8) |
									cub->move[cub->val].elem.colors.alpha;
					if (!(cub->move[cub->val].elem.color == 0x0) && cub->move[cub->val].elem.colors.alpha > 10)
						mlx_put_pixel(cub->img, x, y, cub->move[cub->val].elem.color);
				}
			}
		}
	}
}

void render_sprites(t_cub *cub, t_sprite *sprite)
{
	int stripe;
	int y;

	cub->vars.sprite_x = sprite->x - cub->player.pos.x;
	cub->vars.sprite_y = sprite->y - cub->player.pos.y;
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
		cub->vars.elem.tex_x = (int)(256 * ((stripe - (-cub->vars.sprite_width / 2 + cub->vars.sprite_screen_x)) * sprite->text->width / cub->vars.sprite_width) / 256);
		if (cub->vars.transform_y > 0 && stripe > 0 && stripe < WIDTH && cub->vars.transform_y < cub->raycast.zbuffer[stripe])
		{
			y = cub->vars.draw_start_y;
			while (y < cub->vars.draw_end_y)
			{
				cub->vars.elem.d = (y) * 256 - HEIGHT * 128 + cub->vars.sprite_height * 128;
				cub->vars.elem.tex_y = ((cub->vars.elem.d * sprite->text->height) / cub->vars.sprite_height) / 256;
				if (cub->vars.elem.tex_y < 0)
					cub->vars.elem.tex_y += sprite->text->height;
				if (cub->vars.elem.tex_y >= 0 && (uint32_t)cub->vars.elem.tex_y < sprite->text->height
					&& cub->vars.elem.tex_x >= 0 && (uint32_t)cub->vars.elem.tex_x < sprite->text->width)
				{
					cub->vars.elem.colors.pixel = &sprite->text->pixels[(cub->vars.elem.tex_y * sprite->text->width + cub->vars.elem.tex_x) * 4];
					cub->vars.elem.colors.red = cub->vars.elem.colors.pixel[0];
					cub->vars.elem.colors.green = cub->vars.elem.colors.pixel[1];
					cub->vars.elem.colors.blue = cub->vars.elem.colors.pixel[2];
					cub->vars.elem.colors.alpha = cub->vars.elem.colors.pixel[3];
					double  d = sqrt((cub->vars.sprite_x * cub->vars.sprite_x) + (cub->vars.sprite_y * cub->vars.sprite_y));
					cub->vars.elem.color = get_color_fog(cub->vars.elem.colors.pixel, d);
					if (cub->vars.elem.colors.pixel[3] > 0)
						mlx_put_pixel(cub->img, stripe, y, cub->vars.elem.color);
				}
				y++;
			}
		}
		stripe++;
	}
}
