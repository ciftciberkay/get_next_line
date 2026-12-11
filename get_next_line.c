/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: macbook6 <macbook6@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 16:35:35 by macbook6          #+#    #+#             */
/*   Updated: 2026/12/11 16:35:36 by macbook6         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static t_gnl_buffer	buffer;
	char				probe;

	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, &probe, 0) < 0)
	{
		buffer.left = 0;
		return (NULL);
	}
	return (ft_read_line(fd, &buffer));
}
