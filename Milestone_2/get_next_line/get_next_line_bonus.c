/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ysalama <ysalama@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 14:59:20 by ysalama           #+#    #+#             */
/*   Updated: 2026/12/11 16:49:11 by ysalama          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*extract_line_bonus(char *store);
static char	*extract_remainder_bonus(char *store);
static char	*read_file_bonus(int fd, char *store);

char	*get_next_line(int fd)
{
	static char	*store[MAX_FD];
	char		*line;
	char		*remainder;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= MAX_FD)
		return (NULL);
	store[fd] = read_file_bonus(fd, store[fd]);
	if (!store[fd] || store[fd][0] == '\0')
		return (cleanup_bonus(NULL, NULL, &store[fd]));
	line = extract_line_bonus(store[fd]);
	if (!line)
		return (cleanup_bonus(NULL, NULL, &store[fd]));
	remainder = extract_remainder_bonus(store[fd]);
	if (!remainder)
		return (cleanup_bonus(NULL, line, &store[fd]));
	free(store[fd]);
	store[fd] = remainder;
	return (line);
}

static char	*read_file_bonus(int fd, char *store)
{
	char	*buffer;
	int		err_read;
	char	*joined_store;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (cleanup_bonus(NULL, NULL, &store));
	while (1)
	{
		err_read = read(fd, buffer, BUFFER_SIZE);
		if (err_read == -1)
			return (cleanup_bonus(NULL, buffer, &store));
		if (err_read == 0)
			break ;
		buffer[err_read] = '\0';
		joined_store = ft_strjoin_bonus(store, buffer, err_read);
		if (!joined_store)
			return (cleanup_bonus(NULL, buffer, &store));
		else
			store = joined_store;
		if (ft_strchr_bonus(store, '\n'))
			break ;
	}
	return (cleanup_bonus(store, buffer, NULL));
}

static char	*extract_line_bonus(char *store)
{
	int		i;
	char	*line;

	if (!store)
		return (NULL);
	i = 0;
	while (store[i])
	{
		if (store[i] == '\n')
		{
			line = ft_substr_bonus(store, 0, i + 1);
			if (!line)
				return (NULL);
			return (line);
		}
		i++;
	}
	line = ft_strdup_bonus(store);
	if (!line)
		return (NULL);
	return (line);
}

static char	*extract_remainder_bonus(char *store)
{
	int		new_line;
	int		eol;
	char	*line;

	if (!store)
		return (NULL);
	new_line = 0;
	eol = 0;
	if (!ft_strchr_bonus(store, '\n'))
		return (ft_strdup_bonus(""));
	else
	{
		while (store[new_line] != '\n')
			new_line++;
		while (store[eol])
			eol++;
		line = ft_substr_bonus(store, new_line + 1, eol - (new_line + 1));
		if (!line)
			return (NULL);
		return (line);
	}
}

char	*cleanup_bonus(char *return_value, char *freeable1, char **store)
{
	free(freeable1);
	if (store)
	{
		free(*store);
		*store = NULL;
	}
	return (return_value);
}
