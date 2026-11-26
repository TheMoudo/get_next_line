/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzbair <mzbair@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 11:55:06 by mzbair            #+#    #+#             */
/*   Updated: 2026/11/24 19:06:06 by mzbair           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	is_read_to_buff(char **saved_buffer, int fd)
{
	int		found_n;
	char	*buff;
	int		reading_value;
	char	*temp;

	found_n = 0;
	buff = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buff)
		return (0);
	while (!found_n)
	{
		reading_value = read(fd, buff, BUFFER_SIZE);
		if (reading_value <= 0)
			break ;
		buff[reading_value] = '\0';
		found_n = search_new_line(buff);
		temp = str_join(*saved_buffer, buff);
		free(*saved_buffer);
		*saved_buffer = temp;
	}
	free(buff);
	if (!*saved_buffer || reading_value == -1)
		return (0);
	return (1);
}

char	*get_next_line(int fd)
{
	static char		*saved_buffer = NULL;
	char			*next_line;
	int				i;
	int				found_n;
	char			*temp;

	if (fd < 0 || BUFFER_SIZE < 1)
		return (NULL);
	found_n = search_new_line(saved_buffer);
	if (!found_n && !is_read_to_buff(&saved_buffer, fd))
		return (free(saved_buffer), NULL);
	i = 0;
	while (saved_buffer[i] && saved_buffer[i] != '\n')
		i++;
	if (saved_buffer[i] == '\n')
		i++;
	next_line = malloc(sizeof(char) * (i + 1));
	if (!next_line)
		return (NULL);
	str_cpy(next_line, saved_buffer, i);
	temp = str_dup(saved_buffer + i);
	free(saved_buffer);
	saved_buffer = temp;
	if (saved_buffer[0] == '\0')
	{
		free(saved_buffer);
		saved_buffer = NULL;
	}
	return (next_line);
}
