/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 07:00:24 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/11 15:10:39 by vgaury           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	stack_size(t_stack *s)
{
	int (i) = 0;
	if (!s)
		return (0);
	while (s && ++i)
		s = s->next;
	return (i);
}

int	is_sorted(t_stack *a)
{
	while (a && a->next && a->value < a->next->value)
		a = a->next;
	return (a->next == NULL);
}

int	push_front(t_stack **s, int val)
{
	t_stack	*node;

	node = malloc(sizeof(t_stack));
	if (!node)
		return (1);
	node->value = val;
	node->index = 0;
	node->next = *s;
	*s = node;
	return (0);
}

void	free_stack(t_stack **s)
{
	if (s && *s)
	{
		free_stack(&((*s)->next));
		free(*s);
	}
}

int	ft_atoi(const char *nptr)
{
	int	i;
	int	res;
	int	sign;

	i = 0;
	res = 0;
	sign = 1;
	if (*(nptr + i) == '-' && ++i > 0)
		sign = -sign;
	else if (*(nptr + i) == '+')
		i++;
	while (*(nptr + i) && (*(nptr + i) >= '0' && *(nptr + i) <= '9'))
	{
		res = res * 10 + *(nptr + i) - '0';
		i++;
	}
	return (res * sign);
}
