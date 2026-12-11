/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: macbook6 <macbook6@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 16:35:31 by macbook6          #+#    #+#             */
/*   Updated: 2026/12/11 16:35:32 by macbook6         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	next_byte(int fd, t_gnl_buffer *buffer, char *byte)
{
	ssize_t	count;

	if (buffer->left == 0)
	{
		count = read(fd, buffer->data, sizeof(buffer->data));
		if (count <= 0)
			return ((int)count);
		buffer->next = 0;
		buffer->left = (size_t)count;
	}
	*byte = buffer->data[buffer->next++];
	buffer->left--;
	return (1);
}

static int	reserve_byte(t_gnl_line *line)
{
	char	*data;
	size_t	capacity;
	size_t	i;

	if (line->length + 1 < line->capacity)
		return (1);
	if (line->capacity > SIZE_MAX / 2)
		return (0);
	capacity = line->capacity * 2;
	if (capacity == 0)
		capacity = 16;
	data = malloc(capacity);
	if (!data)
		return (0);
	i = 0;
	while (i < line->length)
	{
		data[i] = line->data[i];
		i++;
	}
	free(line->data);
	line->data = data;
	line->capacity = capacity;
	return (1);
}

char	*ft_read_line(int fd, t_gnl_buffer *buffer)
{
	t_gnl_line	line;
	char		byte;
	int			status;

	line = (t_gnl_line){0};
	status = next_byte(fd, buffer, &byte);
	while (status > 0 && reserve_byte(&line))
	{
		line.data[line.length++] = byte;
		line.data[line.length] = '\0';
		if (byte == '\n')
			return (line.data);
		status = next_byte(fd, buffer, &byte);
	}
	if (status == 0)
		return (line.data);
	free(line.data);
	buffer->left = 0;
	return (NULL);
}
