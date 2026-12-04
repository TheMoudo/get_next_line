/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzbair <mzbair@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 11:02:55 by mzbair            #+#    #+#             */
/*   Updated: 2026/11/27 13:23:09 by mzbair           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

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

# ifndef OPEN_MAX
#  define OPEN_MAX 1024
# endif

# if OPEN_MAX < 0
#  undef OPEN_MAX
#  define OPEN_MAX 0
# endif

char	*get_next_line(int fd);
int		search_nline(char *str);
char	*str_join(char *s1, char *s2);
char	*str_dup(char *str);
void	str_cpy(char *dest, char *src, int size);

#endif
