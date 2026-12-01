/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ysalama <ysalama@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 14:59:40 by ysalama           #+#    #+#             */
/*   Updated: 2026/12/01 15:09:12 by ysalama          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <unistd.h>
# include <stdlib.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

typedef struct s_list
{
	int				fd;
	char			*stash;
	struct s_list	*next;
}					t_list;

char	*get_next_line_bonus(int fd);
char	*cleanup_bonus(char *return_value, char *freeable1, char *freeable2);
char	*ft_strdup_bonus(const char *s);
char	*ft_strchr_bonus(const char *s, int c);
char	*ft_substr_bonus(char const *s, unsigned int start, size_t len);
char	*ft_strjoin_bonus(char *stash, char *buffer, int buffer_size);
void	*ft_memcpy_bonus(void *dest, const void *src, size_t n);
#endif
