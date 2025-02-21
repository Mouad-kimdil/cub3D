# include "../../includes/cub3D_bonus.h"

int	get_rgb(t_color *color)
{
	return (color->r << 24 | color->g << 16 | color->b << 8 | 0xFF);
}

int	get_random_value()
{
	return ((rand() % 12) + 1);
}
