#include "../cub3D.h"

int only_one(char *str)
{
        size_t i;

        i = 0;
        if (!str)
                return (0);
        if (!str[0] || str[0] == '\n')
                return (0);
        while (str[i] && (str[i] == '1' || str[i] == 32 || str[i] == '\t' || str[i] == '\n'))
        {
                i++;
        }
        if (i == ft_strlen(str))
                return (1);

        return (0);
}

void init_info(char *info[7])
{
        info[0] = "NO";
        info[1] = "SO";
        info[2] = "WE";
        info[3] = "EA";
        info[4] = "F";
        info[5] = "C";
        info[6] = NULL;
}

int     check_line(char *info[7], char *line, t_cub *cub)
{
        int i = 0;
        while (info[i])
        {
                if (starts_with(line, info[i]))
                {
                        if (!ft_strcmp(info[i], "F") || !ft_strcmp(info[i], "C")) 
                        {
                                if (!set_info(&info[i], line, cub, 0))
                                {
                                    free(line);
                                    ft_exit("Collooor \n", cub, 1);
                                }
                        }
                        else
                        {
                                if (!set_info(&info[i], line, cub, 1))
                                {
                                    free(line);
                                    ft_exit("Collooor \n", cub, 1);
                                }
                        }
                        return (0);
                }
                i++;
        }
        return (1);
}
