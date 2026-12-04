/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzbair <mzbair@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 11:27:40 by mzbair            #+#    #+#             */
/*   Updated: 2026/11/27 13:23:31 by mzbair           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static int	calculate_next_line_size(char *str)
{
	int	i;

	i = 0;
	while (str[i] && str[i] != '\n')
		i++;
	if (str[i] == '\n')
		i++;
	return (i);
}

static int	read_buff(char **saved_buffer, int fd)
{
	int		found_n;
	char	*buff;
	int		reading_value;
	char	*temp;

	found_n = 0;
	buff = malloc(sizeof(char) * ((size_t)BUFFER_SIZE + 1));
	if (!buff)
		return (0);
	while (!found_n)
	{
		reading_value = read(fd, buff, BUFFER_SIZE);
		if (reading_value <= 0)
			break ;
		buff[reading_value] = '\0';
		found_n = search_nline(buff);
		temp = str_join(*saved_buffer, buff);
		if (!temp)
			return (free(buff), 0);
		free(*saved_buffer);
		*saved_buffer = temp;
	}
	if (!*saved_buffer || reading_value == -1)
		return (free(buff), 0);
	return (free(buff), 1);
}

char	*get_next_line(int fd)
{
	static char		*saved_buffers[OPEN_MAX];
	char			*next_line;
	int				next_line_size;
	char			*temp;

	if (fd < 0 || BUFFER_SIZE < 1 || fd > OPEN_MAX || OPEN_MAX <= 0)
		return (NULL);
	if (!search_nline(saved_buffers[fd]) && !read_buff(&saved_buffers[fd], fd))
		return (free(saved_buffers[fd]), NULL);
	next_line_size = calculate_next_line_size(saved_buffers[fd]);
	next_line = malloc(sizeof(char) * (next_line_size + 1));
	if (!next_line)
		return (NULL);
	str_cpy(next_line, saved_buffers[fd], next_line_size);
	temp = str_dup(saved_buffers[fd] + next_line_size);
	free(saved_buffers[fd]);
	if (!temp)
		return (NULL);
	saved_buffers[fd] = temp;
	if (saved_buffers[fd][0] == '\0')
	{
		free(saved_buffers[fd]);
		saved_buffers[fd] = NULL;
	}
	return (next_line);
}
