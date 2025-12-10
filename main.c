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
#include <stdlib.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>


t_list	*ft_new_node(char *buffer,ssize_t len)
{
	t_list	*elem;
	char *copy;
	int index;
	index = 0;

	elem = malloc(sizeof(t_list));
	if (!elem)
		return (NULL);
	copy = malloc(len + 1);
	if(!copy)
	{
		free(elem);
		return NULL;
	}
	while(buffer[index] < len)
	{
		copy[index] = buffer[index];
		index++;
	}
	copy[index] = '\0';
	elem->content = copy;
	elem->next = NULL;
	return(elem);
}


char *get_next_line(int fd)
{
	char buffer[BUFFER_SIZE + 1];
	ssize_t read_len;
	char *line;
	t_list *first_node;
	buffer[BUFFER_SIZE] = '\0';
	*buffer = '\0';
	read_len = read(fd, buffer, BUFFER_SIZE);
	first_node = ft_new_node(buffer,read_len);

	return line;
}






int main(void){
	int fd;
	char *line;

	fd = open("~/42_stud/GNL-1/GNL.txt", O_RDONLY);
	while(1)
	{
		read(fd,line,BUFFER_SIZE);

		if(line == NULL)
			break;
		printf("%s", line);
		free(line);
	}
	close(fd);
}
