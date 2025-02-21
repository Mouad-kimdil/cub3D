# include "../../includes/cub3D_bonus.h"

void	draw_crosshair(t_cub *cub)
{
	int	size;
	int	i;
	int	j;

	i = -1;
	size = 5;
	while (i <= 1)
	{
		j = -size;
		while (j <= size)
		{
			mlx_put_pixel(cub->img, WIDTH / 2 + i, HEIGHT / 2 + j, 0xFFFFFFFF);
			mlx_put_pixel(cub->img, WIDTH / 2 + j, HEIGHT / 2 + i, 0xFFFFFFFF);
			j++;
		}
		i++;
	}
}

void	put_weapon_pixel(t_cub *cub, int x, int y)
{
	cub->weapon[cub->sp - 1].elem.colors.pixel = &cub->weapon[
		cub->sp - 1].tex->pixels[(cub->weapon[cub->sp - 1].elem.tex_y
			* cub->weapon[cub->sp - 1].tex->width + cub->weapon[
			cub->sp - 1].elem.tex_x) * 4
	];
	cub->weapon[cub->sp - 1].elem.colors.red = cub->weapon[
		cub->sp - 1].elem.colors.pixel[0];
	cub->weapon[cub->sp - 1].elem.colors.green = cub->weapon[
		cub->sp - 1].elem.colors.pixel[1];
	cub->weapon[cub->sp - 1].elem.colors.blue = cub->weapon[
		cub->sp - 1].elem.colors.pixel[2];
	cub->weapon[cub->sp - 1].elem.colors.alpha = cub->weapon[
		cub->sp - 1].elem.colors.pixel[3];
	cub->weapon[cub->sp - 1].elem.color = (cub->weapon[
			cub->sp - 1].elem.colors.red << 24)
		| (cub->weapon[cub->sp - 1].elem.colors.green << 16)
		| (cub->weapon[cub->sp - 1].elem.colors.blue << 8)
		| cub->weapon[cub->sp - 1].elem.colors.alpha;
	if (!(cub->weapon[cub->sp - 1].elem.color == 0x0)
		&& cub->weapon[cub->sp - 1].elem.colors.alpha > 10)
		mlx_put_pixel(cub->img, x, y, cub->weapon[cub->sp - 1].elem.color);
}

void	put_hands_pixel(t_cub *cub, int x, int y)
{
	cub->hands[cub->sp - 1].elem.colors.pixel = &cub->hands[
		cub->sp - 1].tex->pixels[(cub->hands[cub->sp - 1].elem.tex_y
			* cub->hands[cub->sp - 1].tex->width + cub->hands[
			cub->sp - 1].elem.tex_x) * 4
	];
	cub->hands[cub->sp - 1].elem.colors.red = cub->hands[
		cub->sp - 1].elem.colors.pixel[0];
	cub->hands[cub->sp - 1].elem.colors.green = cub->hands[
		cub->sp - 1].elem.colors.pixel[1];
	cub->hands[cub->sp - 1].elem.colors.blue = cub->hands[
		cub->sp - 1].elem.colors.pixel[2];
	cub->hands[cub->sp - 1].elem.colors.alpha = cub->hands[
		cub->sp - 1].elem.colors.pixel[3];
	cub->hands[cub->sp - 1].elem.color = (cub->hands[
			cub->sp - 1].elem.colors.red << 24)
		| (cub->hands[cub->sp - 1].elem.colors.green << 16)
		| (cub->hands[cub->sp - 1].elem.colors.blue << 8)
		| cub->hands[cub->sp - 1].elem.colors.alpha;
	if (!(cub->hands[cub->sp - 1].elem.color == 0x0) && cub->hands[
			cub->sp - 1].elem.colors.alpha > 10)
		mlx_put_pixel(cub->img, x, y, cub->hands[cub->sp - 1].elem.color);
}

void	put_shot_pixel(t_cub *cub, int x, int y)
{
	cub->shot[cub->sp - 1].elem.colors.pixel = &cub->shot[
		cub->sp - 1].tex->pixels[(cub->shot[cub->sp - 1].elem.tex_y
			* cub->shot[cub->sp - 1].tex->width + cub->shot[
			cub->sp - 1].elem.tex_x) * 4
	];
	cub->shot[cub->sp - 1].elem.colors.red = cub->shot[
		cub->sp - 1].elem.colors.pixel[0];
	cub->shot[cub->sp - 1].elem.colors.green = cub->shot[
		cub->sp - 1].elem.colors.pixel[1];
	cub->shot[cub->sp - 1].elem.colors.blue = cub->shot[
		cub->sp - 1].elem.colors.pixel[2];
	cub->shot[cub->sp - 1].elem.colors.alpha = cub->shot[
		cub->sp - 1].elem.colors.pixel[3];
	cub->shot[cub->sp - 1].elem.color = (cub->shot[
			cub->sp - 1].elem.colors.red << 24)
		| (cub->shot[cub->sp - 1].elem.colors.green << 16)
		| (cub->shot[cub->sp - 1].elem.colors.blue << 8)
		| cub->shot[cub->sp - 1].elem.colors.alpha;
	if (!(cub->shot[cub->sp - 1].elem.color == 0x0) && cub->shot[
			cub->sp - 1].elem.colors.alpha > 10)
		mlx_put_pixel(cub->img, x, y, cub->shot[cub->sp - 1].elem.color);
}

void	put_reload_pixel(t_cub *cub, int x, int y)
{
	cub->reload.elem.colors.pixel = &cub->reload.tex->pixels[
		(cub->reload.elem.tex_y * cub->reload.tex->width
			+ cub->reload.elem.tex_x) * 4
	];
	cub->reload.elem.colors.red = cub->reload.elem.colors.pixel[0];
	cub->reload.elem.colors.green = cub->reload.elem.colors.pixel[1];
	cub->reload.elem.colors.blue = cub->reload.elem.colors.pixel[2];
	cub->reload.elem.colors.alpha = cub->reload.elem.colors.pixel[3];
	cub->reload.elem.color = (cub->reload.elem.colors.red << 24)
		| (cub->reload.elem.colors.green << 16)
		| (cub->reload.elem.colors.blue << 8)
		| cub->reload.elem.colors.alpha;
	if (!(cub->reload.elem.color == 0x0)
		&& cub->reload.elem.colors.alpha > 10)
		mlx_put_pixel(cub->img, x, y, cub->reload.elem.color);
}
