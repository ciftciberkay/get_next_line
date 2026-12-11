/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: macbook6 <macbook6@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 16:35:39 by macbook6          #+#    #+#             */
/*   Updated: 2026/12/11 16:35:40 by macbook6         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdint.h>
# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# if BUFFER_SIZE > 0
#  define GNL_BUFFER_SIZE BUFFER_SIZE
# else
#  define GNL_BUFFER_SIZE 1
# endif

typedef struct s_gnl_buffer
{
	char	data[GNL_BUFFER_SIZE];
	size_t	next;
	size_t	left;
}	t_gnl_buffer;

typedef struct s_gnl_line
{
	char	*data;
	size_t	length;
	size_t	capacity;
}	t_gnl_line;

char	*get_next_line(int fd);
char	*ft_read_line(int fd, t_gnl_buffer *buffer);

#endif
