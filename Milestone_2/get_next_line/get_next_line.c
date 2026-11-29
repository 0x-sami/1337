/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ysalama <ysalama@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:42:51 by ysalama           #+#    #+#             */
/*   Updated: 2026/11/29 16:51:30 by ysalama          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*extract_line(char *store);
char	*extract_remainder(char *store);
char	*read_file(int fd, char *store);
char	*cleanup(char *return_value, char *freeable1, char *freeable2);

char	*get_next_line(int fd)
{
	static char	*store;
	char		*line;
	char		*remainder;

	if (fd < 0 || BUFFER_SIZE <= 0)
	{
		cleanup(NULL, store, NULL);
		store = NULL;
		return (NULL);
	}
	store = read_file(fd, store);
	if (!store || store[0] == '\0')
		return (cleanup(NULL, store, NULL));
	line = extract_line(store);
	if (!line)
		return (cleanup(NULL, store, NULL));
	remainder = extract_remainder(store);
	if (!remainder)
		return (cleanup(NULL, store, line));
	free(store);
	store = remainder;
	return (line);
}

char	*read_file(int fd, char *store)
{
	char	*buffer;
	int		err_read;
	char	*joined_store;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (cleanup(NULL, NULL, store));
	while (1)
	{
		err_read = read(fd, buffer, BUFFER_SIZE);
		if (err_read == -1)
			return (cleanup(NULL, buffer, store));
		if (err_read == 0)
			break ;
		else
		{
			buffer[err_read] = '\0';
			joined_store = ft_strjoin(store, buffer, err_read);
			if (!joined_store)
				return (cleanup(NULL, buffer, store));
			else
				store = joined_store;
			if (ft_strchr(store, '\n'))
				break ;
			continue ;
		}
	}
	return (cleanup(store, buffer, NULL));
}

char	*extract_line(char *store)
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

char	*extract_remainder(char *store)
{
	int		new_line;
	int		EOL;
	char	*line;

	if (!store)
		return (NULL);
	new_line = 0;
	EOL = 0;
	if (!ft_strchr(store, '\n'))
		return (ft_strdup(""));
	else
	{
		while (store[new_line] != '\n')
			new_line++;
		while (store[EOL])
			EOL++;
		line = ft_substr(store, new_line + 1, EOL - (new_line + 1));
		if (!line)
			return (NULL);
		return (line);
	}
}

char	*cleanup(char *return_value, char *freeable1, char *freeable2)
{
	free(freeable1);
	free(freeable2);
	return (return_value);
}
