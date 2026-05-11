#include "push_swap.h"
#include <math.h>

//outil

int	position_in_stack(t_stack* a, int index)
{
	int	pos;

	pos = 0;
	while (a)
	{
		if (a->index == index)
			return (pos);
		pos++;
		a = a->next;
	}
	return (-1);
}

int	biggest_index(t_stack* b)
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

void	normalisation(t_stack* a)
{
	t_stack* tmp;
	t_stack* cmp;
	int		rank;

	tmp = a;
	while (tmp)
	{
		rank = 0;
		cmp = a;
		while (cmp)
		{
			if (cmp->value < tmp->value)
				rank++;
			cmp = cmp->next;
		}
		tmp->index = rank;
		tmp = tmp->next;
	}
}

// NBR de chunk

void	calcul_chunk(int size, int* chunk)
{
	int	c;
	int	i;

	i = 1;
	while(i * i < size)
		i++;
	c = i;
	if (c < 5)
		*chunk = 5;
	else
		*chunk = c;
}

/*
** On envoie par chunks progressifs,
** en triant B à la volée :
**  - petits -> bas (rb)
**  - grands -> haut
*/

void	push_to_b(t_stack** a, t_stack** b, int size)
{
	int	chunk;
	int	limit;
	int	pushed;

	pushed = 0;
	calcul_chunk(size, &chunk);
	limit = chunk;
	while (*a)
	{
		if ((*a)->index < limit)
		{
			pb(a, b);
			pushed++;
			if ((*b)->index < limit - chunk / 2)
				rb(b, 1);
		}
		else
			ra(a, 1);
		if (pushed > 0 && pushed % chunk == 0)
			limit += chunk;
		if (limit > size)
			limit = size;
	}
}

/*
** On remonte les plus grands d’abord avec distance minimale :
**  - rb / rrb sur B
**  - rr / rrr quand A peut aussi tourner
*/

void	pull_to_a(t_stack** a, t_stack** b)
{
	int	size;
	int	pos;
	int	max;

	while (*b)
	{
		size = stack_size(*b);
		max = biggest_index(*b);
		pos = position_in_stack(*b, max);
		if (pos <= size / 2)
		{
			while ((*b)->index != max)
			{
				if (*a && (*a)->index > max)
					rr(a, b);
				else
					rb(b, 1);
			}
		}
		else
		{
			while ((*b)->index != max)
			{
				if (*a && (*a)->index > max)
					rrr(a, b);
				else
					rrb(b, 1);
			}
		}
		pa(a, b);
	}
}


void	medium_sort(t_stack** a, t_stack** b)
{
	int	size;

	size = stack_size(*a);
	normalisation(*a);
	push_to_b(a, b, size);
	pull_to_a(a, b);
}

