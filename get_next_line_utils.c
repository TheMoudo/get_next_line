/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzbair <mzbair@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 18:35:59 by mzbair            #+#    #+#             */
/*   Updated: 2026/11/24 18:27:05 by mzbair           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	str_len(char *str)
{
	int	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i])
		i++;
	return (i);
}

void	str_cpy(char *dest, char *src, int size)
{
	int	i;

	if (!src)
		return ;
	i = 0;
	while (src[i] && i < size)
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
}

int		search_new_line(char *str)
{
	int	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
	{
		if (str[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

char	*str_join(char *s1, char *s2)
{
	char	*join;
	int		s1_len;
	int		s2_len;

	s1_len = str_len(s1);
	s2_len = str_len(s2);
	join = malloc(sizeof(char) * (s1_len + s2_len + 1));
	if (!join)
		return (NULL);
	str_cpy(join,s1,s1_len);
	str_cpy(join + s1_len, s2, s2_len);
	free (s1);
	return (join);
}

char	*str_dup(char *str, int index)
{
	char	*dup;
	int		s_len;

	s_len =  str_len(str + index);
	dup = malloc(sizeof(char) * (s_len + 1));
	if (!dup)
		return (NULL);
	str_cpy(dup, str + index, s_len);
	free(str);
	return (dup);
}
