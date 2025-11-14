/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhaouzan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 15:50:53 by zhaouzan          #+#    #+#             */
/*   Updated: 2025/11/12 16:21:07 by zhaouzan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line_bonus.h"

char	*ft_strchr(const char *s, int c)
{
	size_t	inc;

	inc = 0;
	while (s[inc])
	{
		if (s[inc] == (char)c)
			return ((char *)s + inc);
		inc++;
	}
	if (s[inc] == c)
		return ((char *)s + inc);
	return (NULL);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	len_1;
	size_t	len_2;
	size_t	i;
	char	*all;

	len_1 = 0;
	len_2 = 0;
	if (s1)
		len_1 = ft_strlen(s1);
	if (s2)
		len_2 = ft_strlen(s2);
	i = -1;
	all = malloc(len_1 + len_2 + 1);
	if (!all)
		return (NULL);
	while (++i < len_1)
		all[i] = s1[i];
	len_1 = -1;
	while (++len_1 < len_2)
		all[i + len_1] = s2[len_1];
	all[i + len_1] = 0;
	return (all);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*str;
	size_t	idx;
	size_t	size;

	idx = 0;
	if (!s)
		return (NULL);
	size = ft_strlen(s);
	if (start > size)
		return (ft_strdup(""));
	if (len > ft_strlen(s + start))
		len = ft_strlen(s + start);
	str = malloc(len + 1);
	if (!str)
		return (NULL);
	while (s[start + idx] && idx < len)
	{
		str[idx] = s[start + idx];
		idx++;
	}
	str[idx] = 0;
	return (str);
}

char	*ft_strdup(const char *s)
{
	char	*ptr;
	size_t	len;
	size_t	i;

	if (!s)
		return (NULL);
	i = 0;
	len = ft_strlen(s);
	ptr = malloc(sizeof(char) * (len + 1));
	if (!ptr)
		return (NULL);
	while (i < len)
	{
		ptr[i] = s[i];
		i++;
	}
	ptr[i] = 0;
	return (ptr);
}

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}
