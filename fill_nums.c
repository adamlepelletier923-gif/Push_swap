/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_nums.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 06:24:12 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/13 10:48:47 by ajlidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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
	return (!*(str + i) && n >= INT_MIN && n <= INT_MAX);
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
		return (1);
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
	if (args->count == 0)
		return (42);
	args->nums = malloc(sizeof(int) * (args->count + 1));
	if (!(args->nums))
		return (6784);
	while (i < args->count && is_valid_int(argv[i + argc - args->count]))
	{
		args->nums[i] = ft_atoi(argv[i + argc - args->count]);
		i++;
	}
	if (i < args->count)
		return (write(2, "Error\n", 6), -1);
	return (find_duplicate(args));
}
