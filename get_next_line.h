/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: farmoham <farmoham@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 15:38:56 by farmoham          #+#    #+#             */
/*   Updated: 2025/08/24 21:22:40 by farmoham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 100
# endif

char	*get_next_line(int fd);
int		has_newline(const char *line_chunck);
char	*expand_line(char *current_line, char *line_chunck);
int		str_len(const char *str, int all);
void	*free_return(char *ptr1, char *ptr2, char *ptr3);
int		check_leftovers(const char *line_chunck, char **leftovers, int bytes);
char	*leftovers_has_line(char **leftovers, char *line, char *line_chunck);
char	*constructing_line(int fd, int *bytes_read, char *line_chunck,
			char *line);
char	*ft_strdup(const char *str);

#endif
