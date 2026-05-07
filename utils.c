/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 07:00:24 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/07 11:05:15 by vgaury           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	stack_size(t_stack *s)
{
	int	i;

	i = 0;
	while (s)
	{
		i++;
		s = s->next;
	}
	return (i);
}

int	is_sorted(t_stack *a)
{
	while (a && a->next && a->value < a->next->value)
		a = a->next;
	return (a->next == NULL);
}

void	push_front(t_stack **s, int val)
{
	t_stack	*node;

	node = malloc(sizeof(t_stack));
	if (node)
	{
		node->value = val;
		node->next = *s;
		*s = node;
	}
}

void	free_stack(t_stack **s)
{
	t_stack	*tmp;

	while (*s)
	{
		tmp = (*s)->next;
		free(*s);
		*s = tmp;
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

