/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ysalama <ysalama@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:42:51 by ysalama           #+#    #+#             */
/*   Updated: 2026/12/12 11:10:38 by ysalama          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*extract_line(char *store);
static char	*extract_remainder(char *store);
static char	*read_file(int fd, char *store);

char	*get_next_line(int fd)
{
	static char	*store;
	char		*line;
	char		*remainder;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	store = read_file(fd, store);
	if (!store)
		return (NULL);
	if (store[0] == '\0')
		return (cleanup(NULL, NULL, &store));
	line = extract_line(store);
	if (!line)
		return (cleanup(NULL, NULL, &store));
	remainder = extract_remainder(store);
	if (!remainder)
		return (cleanup(line, NULL, &store));
	free(store);
	store = remainder;
	return (line);
}

static char	*read_file(int fd, char *store)
{
	char	*buffer;
	int		err_read;
	char	*joined_store;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (cleanup(NULL, NULL, &store));
	while (1)
	{
		err_read = read(fd, buffer, BUFFER_SIZE);
		if (err_read == -1)
			return (cleanup(NULL, buffer, &store));
		if (err_read == 0)
			break ;
		joined_store = ft_strjoin(store, buffer, err_read);
		if (!joined_store)
			return (cleanup(NULL, buffer, NULL));
		else
			store = joined_store;
		if (ft_strchr(store, '\n'))
			break ;
	}
	return (cleanup(store, buffer, NULL));
}

static char	*extract_line(char *store)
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
			line = ft_substr(store, 0, i + 1);
			if (!line)
				return (NULL);
			return (line);
		}
		i++;
	}
	line = ft_strdup(store);
	if (!line)
		return (NULL);
	return (line);
}

static char	*extract_remainder(char *store)
{
	int		new_line;
	int		eol;
	char	*line;

	if (!store)
		return (NULL);
	new_line = 0;
	eol = 0;
	if (!ft_strchr(store, '\n'))
		return (NULL);
	else
	{
		while (store[new_line] != '\n')
			new_line++;
		while (store[eol])
			eol++;
		line = ft_substr(store, new_line + 1, eol - (new_line + 1));
		if (!line)
			return (NULL);
		return (line);
	}
}

char	*cleanup(char *return_value, char *freeable1, char **store)
{
	free(freeable1);
	if (store)
	{
		free(*store);
		*store = NULL;
	}
	return (return_value);
}
