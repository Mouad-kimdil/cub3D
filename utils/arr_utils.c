#include "../cub3D.h"

size_t arr_len(char **arr)
{
        size_t i;

        i = 0;
        if (!arr)
                return (0);
        while (arr[i])
                i++;
        return (i);
}

char **add_arr(char **arr, char *str)
{
        char    **new_arr;
        size_t  len;
        int     i;

        len = arr_len(arr);
        i = 0;
        new_arr = malloc(sizeof(char *) * (len + 2));
        if (!new_arr)
                return (NULL);
        while (arr && arr[i])
        {
                new_arr[i] = strdup(arr[i]);
                i++;
        }
        arr_free(arr);
        if (str)
                new_arr[i++] = strdup(str);
        new_arr[i] = NULL; 
        return (new_arr);
}
