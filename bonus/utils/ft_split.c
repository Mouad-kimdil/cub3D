/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/11 16:55:39 by hel-asli          #+#    #+#             */
/*   Updated: 2025/01/06 11:27:33 by hel-asli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

int	count_words(char const *s)
{
	int		count;

	if (!s)
		return (0);
	count = 0;
	while (*s)
	{
		if (!ft_is_space(*s))
		{
			count++;
			while (!ft_is_space(*s) && *s)
				s++;
		}
		else
			s++;
	}
	return (count);
}

char	**split_free(char **split)
{
	int	i;

	i = 0;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
	return (NULL);
}

char	*split_word(char *str)
{
	int		i;
	int		j;
	char	*word;

	i = 0;
	j = 0;
	while (str[i] && !ft_is_space(str[i]))
		i++;
	word = (char *)malloc(sizeof(char) * (i + 1));
	if (!word)
		return (NULL);
	while (j < i)
	{
		word[j] = str[j];
		j++;
	}
	word[j] = '\0';
	return (word);
}

char	**ft_split(char const *s)
{
	int		i;
	char	**split;

	i = 0;
	split = (char **)malloc(sizeof(char *) * (count_words(s) + 1));
	if (!split || !s)
		return (NULL);
	while (*s)
	{
		while (*s && ft_is_space(*s))
			s++;
		if (*s)
		{
			split[i] = split_word((char *)s);
			if (!split[i])
				return (split_free(split));
			i++;
			s++;
		}
		while (*s && !ft_is_space(*s))
			s++;
	}
	split[i] = NULL;
	return (split);
}
