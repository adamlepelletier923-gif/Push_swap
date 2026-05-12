/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args_managment.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 08:51:05 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/12 17:05:46 by vgaury           ###   ########.fr       */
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

static int	is_valid_int(char *str)
{
	long (n) = 0;
	int (i) = 0;
	if (!str || !*str)
		return (0);
	if (*str == '-' || *str == '+')
		i++;
	while (*(str + i) && *(str + i) >= '0' && *(str + i) <= '9')
	{
		n = n * 10 + *(str + i) - '0';
		i++;
	}
	return (!*(str + i) && n > INT_MIN && n < INT_MAX);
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

static int	is_in(int *l, int n, int index)
{
	int (i) = 0;
	while (i < index && *(l + i) != n)
		i++;
	return (i < index);
}

static int	find_duplicate(t_args *args)
{
	int *(n);
	int (i);
	n = malloc(sizeof(int) * (args->count));
	if (!n)
		return (-1);
	i = 0;
	while (i < args->count && !is_in(n, args->nums[i], i))
	{
		n[i] = args->nums[i];
		i++;
	}
	if (free(n), i < args->count)
		return (write(2, "Error\n", 6), 1);
	return (0);
}

int	fill_nums(int argc, char **argv, t_args *args)
{
	int (i) = 0;
	args->nums = malloc(sizeof(int) * (args->count + 1));
	while (i < args->count && is_valid_int(argv[i + argc - args->count]))
	{
		args->nums[i] = ft_atoi(argv[i + argc - args->count]);
		i++;
	}
	if (i < args->count)
		return (write(2, "Error\n", 6), -1);
	return (find_duplicate(args));
}
