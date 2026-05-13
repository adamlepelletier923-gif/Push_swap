/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 07:45:43 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/13 07:45:46 by vgaury           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// verifie si un index est dans un chunk
int	inside(int index, int start, int end)
{
	return (index >= start && index <= end);
}

// trouve le plus grand index dans b
int	biggest_index(t_stack *b)
{
	int	max;

	max = b->index;
	while (b)
	{
		if (b->index > max)
			max = b->index;
		b = b->next;
	}
	return (max);
}

// trouve la position d'un index
int	position_in_stack(t_stack *a, int index)
{
	int	position;

	position = 0;
	while (a)
	{
		if (a->index == index)
			return (position);
		a = a->next;
		position++;
	}
	return (-1);
}

// calcule le nombre de chunks
void	calcul(int size, int *chunk_count, int *chunk_size)
{
	if (size <= 100)
		*chunk_count = 5;
	else
		*chunk_count = 11;
	*chunk_size = size / *chunk_count;
	if (*chunk_size <= 0)
		*chunk_size = 1;
}
