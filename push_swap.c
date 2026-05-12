/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 06:53:46 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/12 07:36:06 by ajlidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>
/*
int	main(int argc, char **argv)
{
	int (i) = 1;
	t_stack *(a) = NULL;
	t_stack *(b) = NULL;
	if (argc == 1)
		return (0);
	while (i < argc)
	{
		push_front(&a, ft_atoi(argv[i]));
		i++;
	}
	medium_sort(&a, &b);
	i = 1;
	while (a)
	{
		printf("%d,", a->value);
		a = a->next;
	}
	return (0);
}*/
double	disorder_metric(t_stack* a)
{
	int		mistakes;
	int		total_pairs;
	t_stack* tmp;
	t_stack* compare;

	mistakes = 0;
	total_pairs = 0;
	tmp = a;
	while (tmp)
	{
		compare = tmp->next;
		while (compare)
		{
			if (tmp->value > compare->value)
				mistakes++;
			total_pairs++;
			compare = compare->next;
		}
		tmp = tmp->next;
	}
	if (total_pairs == 0)
		return (0);
	return ((double)mistakes / total_pairs);
}
int	main(int argc, char** argv)
{
	int		i;
	t_stack* a;
	t_stack* b;
	double	disorder;

	a = NULL;
	b = NULL;
	if (argc == 1)
		return (0);
	i = argc - 1;
	while (i > 0)
	{
		push_front(&a, ft_atoi(argv[i]));
		i--;
	}
	if (!is_sorted(a))
	{
		disorder = disorder_metric(a);
		if (disorder < 0.2)
			sort_simple(&a, &b);
		else if (disorder < 0.5)
			sort_medium(&a, &b);
		else
			sort_complex(&a, &b);
	}
	free_stack(a);
	free_stack(b);
	return (0);
}

