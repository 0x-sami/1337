/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ysalama <ysalama@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:43:54 by ysalama           #+#    #+#             */
/*   Updated: 2026/11/29 16:44:03 by ysalama          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_strdup(const char *s)
{
	char	*ptr;
	int		s_len;

	if (!s)
		return (NULL);
	s_len = 0;
	while (*s++)
		s_len++;
	ptr = malloc(s_len * sizeof(char) + 1);
	if (!ptr)
		return (NULL);
	ft_memcpy(ptr, s, s_len + 1);
	return (ptr);
}

char	*ft_strchr(const char *s, int c)
{
	char	*str;
	int		i;
	int		s_len;

	i = 0;
	str = (char *)s;
	s_len = 0;
	while (*s++)
		s_len++;
	if (c == 0)
		return (&str[s_len]);
	while (str[i])
	{
		if (str[i] == (char)c)
			return (&str[i]);
		i++;
	}
	return (NULL);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*sub;
	size_t	s_len;

	if (!s)
		return (NULL);
	s_len = 0;
	while (*s++)
		s_len++;
	if (start >= s_len)
		return (ft_strdup(""));
	if (len >= s_len)
		len = s_len - start;
	sub = malloc(len * sizeof(char) + 1);
	if (!sub)
		return (NULL);
	ft_memcpy(sub, s + start, len + 1);
	return (sub);
}

char	*ft_strjoin(char *stash, char *buffer, int buffer_size)
{
	char	*joined;
	size_t	stash_len;
	size_t	buffer_len;
	int		i;

	if (!stash || !buffer)
		return (NULL);
	while (*stash++)
		stash_len++;
	joined = malloc((stash_len + buffer_size) + 1);
	if (!joined)
		return (NULL);
	i = -1;
	while (stash[++i])
		joined[i] = stash[i];
	i = -1;
	while (buffer[++i])
	{
		joined[stash_len] = buffer[i];
		stash_len++;
	}
	joined[stash_len] = '\0';
	free(stash);
	return (joined);
}

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t		i;
	char		*p_d;
	const char	*p_s;

	i = 0;
	p_d = dest;
	p_s = src;
	while (n-- > 0)
	{
		p_d[i] = p_s[i];
		i++;
	}
	return (dest);
}
