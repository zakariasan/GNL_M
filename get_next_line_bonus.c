/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhaouzan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 15:49:05 by zhaouzan          #+#    #+#             */
/*   Updated: 2025/11/14 11:09:47 by zhaouzan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ft_next_line(char **buff)
{
	char	*tmp;
	char	*line;

	tmp = ft_strchr(*buff, '\n');
	if (tmp)
	{
		line = ft_substr(*buff, 0, tmp - *buff + 1);
		tmp = ft_strdup(tmp + 1);
		free(*buff);
		*buff = tmp;
		if (!*buff || **buff == '\0')
		{
			free(*buff);
			*buff = NULL;
		}
	}
	else
	{
		line = ft_strdup(*buff);
		free(*buff);
		*buff = NULL;
	}
	return (line);
}

char	*ft_get_line(char *gnl, char *buff, int fd)
{
	char	*tmp;
	int		b_r;

	b_r = 1;
	while (b_r > 0)
	{
		b_r = read(fd, buff, BUFFER_SIZE);
		if (b_r < 0)
			return (NULL);
		if (b_r == 0)
			return (gnl);
		buff[b_r] = 0;
		if (gnl)
		{
			tmp = ft_strjoin(gnl, buff);
			free(gnl);
			gnl = tmp;
		}
		else
			gnl = ft_strdup(buff);
		if (ft_strchr(buff, '\n'))
			return (gnl);
	}
	return (gnl);
}

char	*get_next_line(int fd)
{
	static char	*gnl[1024];
	char		*buff;

	buff = NULL;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if ((size_t)BUFFER_SIZE > SIZE_MAX - 1)
		return (NULL);
	buff = malloc((size_t)(BUFFER_SIZE + 1));
	if (!buff)
		return (NULL);
	gnl[fd] = ft_get_line(gnl[fd], buff, fd);
	free(buff);
	if (!gnl[fd])
		return (NULL);
	return (ft_next_line(&gnl[fd]));
}
