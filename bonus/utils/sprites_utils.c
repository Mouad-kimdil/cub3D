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
