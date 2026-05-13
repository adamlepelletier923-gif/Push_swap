/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args_managment.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 08:51:05 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/13 07:09:39 by vgaury           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	ft_strcmp(const char *s1, const char *s2)
{
	size_t (i) = 0;
	while (*(s1 + i) && *(s2 + i) && *(s1 + i) == *(s2 + i))
		i++;
	return ((unsigned char)(*(s1 + i)) - (unsigned char)(*(s2 + i)));
}

static int	is_valid_flag(char *flag, t_args *args)
{
	if (!ft_strcmp(flag, "--adaptive"))
		return (args->strategy = ADAPTIVE, 1);
	else if (!ft_strcmp(flag, "--simple"))
		return (args->strategy = SIMPLE, 1);
	else if (!ft_strcmp(flag, "--medium"))
		return (args->strategy = MEDIUM, 1);
	else if (!ft_strcmp(flag, "--complex"))
		return (args->strategy = COMPLEX, 1);
	else if (!ft_strcmp(flag, "--bench"))
		return (args->bench = 1, 1);
	return (0);
}

void	set_args_count(int argc, char **argv, t_args *args)
{
	if (is_valid_flag(argv[1], args) && argc != 1)
	{
		if (args->bench == 1 && argc >= 3)
		{
			if (is_valid_flag(argv[2], args))
				args->count = argc - 3;
			else
				args->count = argc - 2;
		}
		else
			args->count = argc - 2;
	}
	else
		args->count = argc - 1;
}
