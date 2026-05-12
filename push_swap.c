/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 06:53:46 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/12 07:28:54 by vgaury           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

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
	//sort_simple(&a, &b);
	//sort_medium(&a, &b);
	sort_complex(&a, &b);
	i = 1;
	while (a)
	{
		printf("%d,", a->value);
		a = a->next;
	}
	return (free_stack(&a), free_stack(&b), 0);
}
