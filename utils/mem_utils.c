
#include "../cub3D.h"

void arr_free(char **str)
{
        int i = 0;
        if (str)
        {
                while (str[i])
                {
                        free(str[i]);
                        i++;
                }
                free(str);
        }
}

void clean_cub(t_cub *cub)
{
        if (cub->map.fd >= 0)
                close(cub->map.fd);
        free(cub->map.north_texture);
        free(cub->map.south_texture);
        free(cub->map.east_texture);
        free(cub->map.west_texture);
        arr_free(cub->map.map);
        arr_free(cub->map.dup_map);
}