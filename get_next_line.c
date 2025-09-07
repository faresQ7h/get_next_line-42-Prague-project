/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: farmoham <farmoham@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 15:18:12 by farmoham          #+#    #+#             */
/*   Updated: 2025/08/24 21:25:03 by farmoham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	*free_return(char *ptr1, char *ptr2, char *ptr3)
{
	free(ptr1);
	free(ptr2);
	free(ptr3);
	return (NULL);
}

int	str_len(const char *str, int all)
{
	int	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
	{
		if (!all && str[i] == '\n')
		{
			i++;
			break ;
		}
		i++;
	}
	return (i);
}

char	*expand_line(char *current_line, char *line_chunck)
{
	char	*new_line;
	int		i;
	int		j;

	new_line = malloc(str_len(current_line, 0) + str_len(line_chunck, 0) + 1);
	if (!new_line)
		return (free_return(new_line, NULL, NULL));
	i = 0;
	j = 0;
	while (current_line && current_line[i])
	{
		new_line[i] = current_line[i];
		i++;
	}
	while (line_chunck[j])
	{
		new_line[i++] = line_chunck[j];
		if (line_chunck[j++] == '\n')
			break ;
	}
	new_line[i] = '\0';
	free(current_line);
	return (new_line);
}

int	has_newline(const char *line_chunck)
{
	int	line_index;
	int	newline;

	line_index = 0;
	newline = 0;
	if (!line_chunck)
		return (0);
	while (line_chunck[line_index])
	{
		if (line_chunck[line_index] == '\n')
		{
			newline = 1;
			break ;
		}
		line_index++;
	}
	return (newline);
}

char	*get_next_line(int fd)
{
	static char	*leftovers;
	char		*line;
	char		*line_chunck;
	int			bytes;

	line_chunck = malloc(BUFFER_SIZE + 1);
	line = NULL;
	if (!line_chunck || fd < 0 || BUFFER_SIZE <= 0)
	{
		leftovers = free_return(line_chunck, leftovers, line);
		return (NULL);
	}
	if (has_newline(leftovers))
		return (leftovers_has_line(&leftovers, line, line_chunck));
	if (leftovers)
		line = expand_line(line, leftovers);
	line = constructing_line(fd, &bytes, line_chunck, line);
	leftovers = free_return(leftovers, NULL, NULL);
	if (check_leftovers(line_chunck, &leftovers, bytes) || !line || bytes < 0)
	{
		leftovers = free_return(line, leftovers, line_chunck);
		return (NULL);
	}
	free(line_chunck);
	return (line);
}
