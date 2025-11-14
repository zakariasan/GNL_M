/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhaouzan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 15:49:05 by zhaouzan          #+#    #+#             */
/*   Updated: 2025/11/14 11:08:58 by zhaouzan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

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
		{
			free(gnl);
			return (NULL);
		}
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
	static char	*gnl;
	char		*buff;

	buff = NULL;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if ((size_t)BUFFER_SIZE > SIZE_MAX - 1)
		return (NULL);
	buff = malloc((size_t)(BUFFER_SIZE + 1));
	if (!buff)
		return (NULL);
	gnl = ft_get_line(gnl, buff, fd);
	free(buff);
	if (!gnl)
		return (NULL);
	return (ft_next_line(&gnl));
}
