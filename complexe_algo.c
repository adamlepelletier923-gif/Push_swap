/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complexe_algo.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 07:47:07 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/12 15:37:26 by ajlidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	arr_sort(int *arr, int size)
{
	int (i) = 0;
	int (j);
	int (tmp);
	while (i < size - 1)
	{
		j = i + 1;
		while (j < size)
		{
			if (arr[i] > arr[j])
			{
				tmp = arr[i];
				arr[i] = arr[j];
				arr[j] = tmp;
			}
			j++;
		}
		i++;
	}
}

static int	normalize(t_stack **a, int size)
{
	t_stack *(tmp) = *a;
	int (i) = 0;
	int *(arr) = malloc(sizeof(int) * size);
	if (!arr)
		return (1);
	tmp = *a;
	while (tmp)
	{
		arr[i++] = tmp->value;
		tmp = tmp->next;
	}
	arr_sort(arr, size);
	tmp = *a;
	while (tmp)
	{
		i = 0;
		while (arr[i] != tmp->value)
			i++;
		tmp->index = i;
		tmp = tmp->next;
	}
	return (free(arr), 0);
}

static int	get_max_bits(int size)
{
	int (bits) = 0;
	while ((1 << bits) <= size - 1)
		bits++;
	return (bits);
}

int	sort_complex(t_stack **a, t_stack **b, t_stats *stats)
{
	int (i);
	int (size) = stack_size(*a);
	int (bit) = 0;
	if (size <= 1 || is_sorted(*a))
		return (0);
	if (size == 2)
		return (sort_two(a, stats), 0);
	if (size == 3)
		return (sort_three(a, stats), 1);
	int (max_bits) = (!normalize(a, size)) * get_max_bits(size);
	if (!max_bits)
		return (1);
	while (bit < max_bits)
	{
		i = 0;
		while (i++ < size)
		{
			(void)((((((*a)->index >> bit) & 1) && (ra(a, 1, stats), 1)))
				|| (pb(a, b, stats), 0));
		}
		while (*b)
			pa(a, b, stats);
		bit++;
	}
	return (0);
}
