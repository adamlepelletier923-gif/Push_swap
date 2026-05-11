/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 06:53:46 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/11 16:40:02 by ajlidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

int	main(int argc, char **argv)
{
	int	i;
	t_stack	*a;
	t_stack *b;

	if (argc == 1)
		return (0);
	i = 1;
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
}
