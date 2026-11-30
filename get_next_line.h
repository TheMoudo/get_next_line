/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzbair <mzbair@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 14:55:56 by mzbair            #+#    #+#             */
/*   Updated: 2026/11/24 19:02:59 by mzbair           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>
# include <stdint.h>

# ifdef BUFFER_SIZE
#  if BUFFER_SIZE < 0 || BUFFER_SIZE >= PTRDIFF_MAX
#   undef BUFFER_SIZE
#   define BUFFER_SIZE 0
#  endif
# endif

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 3
# endif

char	*get_next_line(int fd);
int		search_new_line(char *str);
char	*str_join(char *s1, char *s2);
char	*str_dup(char *str);
void	str_cpy(char *dest, char *src, int size);

#endif
