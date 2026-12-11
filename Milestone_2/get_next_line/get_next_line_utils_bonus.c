/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ysalama <ysalama@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 14:59:58 by ysalama           #+#    #+#             */
/*   Updated: 2026/12/11 12:42:40 by ysalama          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ft_strdup_bonus(const char *s)
{
	char	*ptr;
	int		s_len;

	if (!s)
		return (NULL);
	s_len = ft_strchr_bonus(s, '\0') - s;
	ptr = malloc(s_len * sizeof(char) + 1);
	if (!ptr)
		return (NULL);
	ft_memcpy_bonus(ptr, s, s_len + 1);
	return (ptr);
}

char	*ft_strchr_bonus(const char *s, int c)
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

char	*ft_substr_bonus(char const *s, unsigned int start, size_t len)
{
	char	*sub;
	size_t	s_len;

	if (!s)
		return (NULL);
	s_len = ft_strchr_bonus(s, '\0') - s;
	if (start >= s_len)
		return (ft_strdup_bonus(""));
	if (len >= s_len - start)
		len = s_len - start;
	sub = malloc(len * sizeof(char) + 1);
	if (!sub)
		return (NULL);
	ft_memcpy_bonus(sub, s + start, len);
	sub[len] = '\0';
	return (sub);
}

char	*ft_strjoin_bonus(char *store, char *buffer, int buffer_size)
{
	char	*joined;
	size_t	store_len;
	int		i;

	if (!store)
		store = ft_strdup_bonus("");
	if (!store || !buffer)
		return (NULL);
	store_len = ft_strchr_bonus(store, '\0') - store;
	joined = malloc((store_len + buffer_size) + 1);
	if (!joined)
		return (cleanup_bonus(NULL, store, NULL));
	i = -1;
	while (store[++i])
		joined[i] = store[i];
	i = 0;
	while (i < buffer_size)
	{
		joined[store_len + i] = buffer[i];
		i++;
	}
	joined[store_len + buffer_size] = '\0';
	free(store);
	return (joined);
}

void	*ft_memcpy_bonus(void *dest, const void *src, size_t n)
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
