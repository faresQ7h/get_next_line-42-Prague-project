/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: farmoham <farmoham@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 19:14:16 by farmoham          #+#    #+#             */
/*   Updated: 2025/08/24 21:25:00 by farmoham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_strdup(const char *str)
{
	int		i;
	char	*ptr;

	i = 0;
	while (str[i])
		i++;
	ptr = malloc((i + 1) * sizeof(char));
	if (ptr == NULL)
		return (NULL);
	i = 0;
	while (str[i])
	{
		ptr[i] = str[i];
		i++;
	}
	ptr[i] = '\0';
	return (ptr);
}

void	ft_strcpy(const char *src, char *dest, int newline_pos)
{
	int	i;

	i = 0;
	while (src[newline_pos])
		dest[i++] = src[newline_pos++];
	dest[i] = '\0';
}

int	check_leftovers(const char *line_chunck, char **leftovers, int bytes)
{
	int	newline_pos;
	int	index;

	newline_pos = -1;
	if (bytes <= 0)
		return (0);
	index = 0;
	while (line_chunck[index])
	{
		if (line_chunck[index++] == '\n' && line_chunck[index])
		{
			newline_pos = index;
			*leftovers = malloc(str_len(&line_chunck[newline_pos], 1) + 1);
			if (!*leftovers)
				return (1);
			break ;
		}
	}
	if (newline_pos == -1)
		*leftovers = NULL;
	else
		ft_strcpy(line_chunck, *leftovers, newline_pos);
	return (0);
}

char	*leftovers_has_line(char **leftovers, char *line, char *line_chunck)
{
	char	*temp;

	free(line_chunck);
	line = expand_line(line, *leftovers);
	temp = ft_strdup(*leftovers);
	if (!temp || !line)
	{
		*leftovers = free_return(temp, *leftovers, line);
		return (NULL);
	}
	free(*leftovers);
	*leftovers = NULL;
	if (check_leftovers(temp, leftovers, 1))
	{
		*leftovers = free_return(temp, *leftovers, line);
		return (NULL);
	}
	free(temp);
	return (line);
}

char	*constructing_line(int fd, int *bytes, char *line_chunck, char *line)
{
	*bytes = read(fd, line_chunck, BUFFER_SIZE);
	while (*bytes > 0)
	{
		line_chunck[(*bytes)] = '\0';
		line = expand_line(line, line_chunck);
		if (!line)
			return (NULL);
		if (has_newline(line_chunck))
			return (line);
		*bytes = read(fd, line_chunck, BUFFER_SIZE);
	}
	return (line);
}
