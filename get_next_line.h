/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yasmine.aichi <yasmine.aichi@learner.42.t  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 19:53:59 by yasmine.aichi     #+#    #+#             */
/*   Updated: 2025/12/08 20:04:02 by yasmine.aichi    ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_GNL_H
# define FT_GNL_H
# include <stdlib.h>
# include <unistd.h>

# define BUFFER_SIZE 5

typedef struct s_list
{
	struct s_list	*next;
	char			*content;
}					t_list;

char				*get_next_line(int fd);
t_list				*ft_new_node(char *buffer, ssize_t len);

#endif
