/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nibrahee <nibrahee@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 11:50:41 by nibrahee          #+#    #+#             */
/*   Updated: 2026/01/11 11:40:36 by nibrahee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_file(int fd, char *stat_buffer);
static char	*extract_line(char *stat_buffer);
static char	*move_to_next_line(char *buffer);

char	*get_next_line(int fd)
{
	static char	*buffer;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = read_file(fd, buffer);
	if (!buffer)
		return (NULL);
	line = extract_line(buffer);
	if (!line)
		return (free(buffer), buffer = NULL, NULL);
	buffer = move_to_next_line(buffer);
	return (line);
}

static char	*read_file(int fd, char *stat_buffer)
{
	int			read_bytes;
	char		*buffer;
	char		*temp;

	if (BUFFER_SIZE < 0)
		return (NULL);
	if (!stat_buffer)
		stat_buffer = ft_strdup("");
	buffer = (char *)malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buffer)
		return (NULL);
	read_bytes = 1;
	while (!ft_strchr(stat_buffer, '\n') && read_bytes > 0)
	{
		read_bytes = read(fd, buffer, BUFFER_SIZE);
		if (read_bytes < 0)
			return (free(buffer), free(stat_buffer), NULL);
		buffer[read_bytes] = '\0';
		temp = stat_buffer;
		stat_buffer = ft_strjoin(stat_buffer, buffer);
		free(temp);
		if (!stat_buffer)
			return (free(buffer), NULL);
	}
	return (free(buffer), stat_buffer);
}

static char	*extract_line(char *buffer)
{
	char		*line;
	int			i;

	i = 0;
	if (!buffer[i])
		return (NULL);
	while (buffer[i] && buffer[i] != '\n')
		i++;
	line = ft_substr(buffer, 0, i + (buffer[i] == '\n'));
	return (line);
}

static char	*move_to_next_line(char *buffer)
{
	char		*temp;
	int			i;

	i = 0;
	temp = buffer;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (!buffer[i])
		return (free(buffer), NULL);
	buffer = ft_substr(buffer, i + 1, ft_strlen(buffer) - i - 1);
	free(temp);
	return (buffer);
}
