/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mazaid <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/29 12:29:51 by mazaid            #+#    #+#             */
/*   Updated: 2024/12/29 12:29:54 by mazaid           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

void	send_length(int pid, unsigned int len)
{
	int	i;

	i = 0;
	while (i < 32)
	{
		if ((len >> i) & 1)
			kill(pid, SIGUSR2);
		else
			kill(pid, SIGUSR1);
		usleep(300);
		i++;
	}
}

void	send_string(int pid, char *str)
{
	int	i;
	int	bit;

	i = 0;
	while (str[i])
	{
		bit = 0;
		while (bit < 8)
		{
			if ((str[i] >> bit) & 1)
				kill(pid, SIGUSR2);
			else
				kill(pid, SIGUSR1);
			usleep(300);
			bit++;
		}
		i++;
	}
}

void	send_bit(int pid, char *str, unsigned int len)
{
	send_length(pid, len);
	send_string(pid, str);
}

int	main(int argc, char **argv)
{
	int		pid;
	char	*str;

	if (argc == 3)
	{
		pid = ft_atoi(argv[1]);
		if (pid < 0)
			return (0);
		str = argv[2];
		send_bit(pid, str, ft_strlen(str));
	}
}
