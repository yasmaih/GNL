/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yasmine.aichi <yasmine.aichi@learner.42.t  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 20:04:33 by yasmine.aichi     #+#    #+#             */
/*   Updated: 2025/12/10 21:16:20 by yasmine.aichi    ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

void	free_lst(t_list **lst)
{
	t_list	*temp;
	t_list	*next;

	if (!lst || !*lst)
		return ;
	temp = *lst;
	while (temp)
	{
		next = temp->next;
		if (temp->content)
			free(temp->content);
		free(temp);
		temp = next;
	}
	*lst = NULL;
}

void	ft_lst_addback(t_list **lst, t_list *new)
{
	t_list	*temp;

	if (*lst == NULL)
	{
		*lst = new;
		return ;
	}
	temp = *lst;
	while (temp->next)
		temp = temp->next;
	temp->next = new;
}

ssize_t	ft_new_node(char *buffer, ssize_t len, t_list **list)
{
	t_list	*new_node;
	ssize_t	index;

	new_node = malloc(sizeof(t_list));
	if (!new_node)
		return (-1);
	new_node->next = NULL;
	new_node->content = malloc(len + 1);
	if (!new_node->content)
		return (free(new_node), -1);
	ft_lst_addback(list, new_node);
	index = 0;
	while (index < len)
	{
		new_node->content[index] = buffer[index];
		if (buffer[index] == '\n')
			return (new_node->content[index + 1] = '\0', index + 1);
		index++;
	}
	new_node->content[index] = '\0';
	return (index);
}

size_t	ft_lst_len(t_list *lst)
{
	t_list	*temp;
	size_t	index;
	size_t	l_index;

	l_index = 0;
	temp = lst;
	while (temp)
	{
		index = 0;
		while (temp->content[index])
		{
			index++;
			l_index++;
		}
		temp = temp->next;
	}
	return (l_index);
}

char	*ft_lst_join(t_list *lst)
{
	t_list	*temp;
	size_t	index;
	size_t	l_index;
	char	*line;

	line = (char *)malloc(sizeof(char) * (ft_lst_len(lst) + 1));
	if (!line)
		return (NULL);
	l_index = 0;
	temp = lst;
	while (temp)
	{
		index = 0;
		while (temp->content[index])
			line[l_index++] = temp->content[index++];
		temp = temp->next;
	}
	line[l_index] = '\0';
	return (line);
}

static ssize_t	process_buffer(t_list **lst, char *buf, ssize_t *pos,
		ssize_t *len)
{
	ssize_t	line_len;

	if (*pos < *len)
	{
		line_len = ft_new_node(buf + *pos, *len - *pos, lst);
		if (line_len < *len - *pos)
		{
			*pos += line_len;
			return (1);
		}
		*pos = 0;
		*len = 0;
	}
	return (0);
}

ssize_t	read_content(int fd, t_list **lst, ssize_t *pos, ssize_t *len)
{
	static char	buffer[BUFFER_SIZE];
	ssize_t		line_len;

	if (process_buffer(lst, buffer, pos, len))
		return (1);
	*len = read(fd, buffer, BUFFER_SIZE);
	while (*len > 0)
	{
		line_len = ft_new_node(buffer, *len, lst);
		if (line_len < *len)
		{
			*pos = line_len;
			return (1);
		}
		*len = read(fd, buffer, BUFFER_SIZE);
	}
	return (*len);
}

char	*get_next_line(int fd)
{
	static ssize_t	buffer_pos = 0;
	static ssize_t	buffer_len = 0;
	t_list			*lst;
	char			*line;
	ssize_t			result;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	lst = NULL;
	result = read_content(fd, &lst, &buffer_pos, &buffer_len);
	if (result < 0)
		return (free_lst(&lst), NULL);
	if (result == 0 && lst == NULL)
		return (NULL);
	line = ft_lst_join(lst);
	free_lst(&lst);
	return (line);
}

int	main(void)
{
	int		fd;
	char	*line;
	int		line_count;

	fd = open("GNL.txt", O_RDONLY);
	if (fd < 0)
	{
		printf("Erreur: impossible d'ouvrir le fichier\n");
		return (1);
	}
	line_count = 1;
	printf("=== Lecture du fichier ===\n");
	while (1)
	{
		line = get_next_line(fd);
		if (line == NULL)
			break ;
		printf("Ligne %d: %s", line_count, line);
		free(line);
		line_count++;
	}
	printf("=== Fin de la lecture ===\n");
	close(fd);
	return (0);
}
