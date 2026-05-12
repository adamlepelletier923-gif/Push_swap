#include "push_swap.h"

// la fonction inside vérifie si un index est compris entre un start et un end
int	inside(int index, int start, int end)
{
	return (index >= start && index <= end);
}
// la fonction biggest_index trouve le plus grand index dans la stack b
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
// la fonction position_in_stack trouve la position d'un index dans la stack a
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
// la fonction normalisation attribue à chaque élément de la stack a un index correspondant à sa position dans l'ordre trié
void	normalisation(t_stack *a)
{
	t_stack	*tmp;
	t_stack	*compare;
	int		compteur;

	tmp = a;
	while (tmp)
	{
		compteur = 0;
		compare = a;
		while (compare)
		{
			if (compare->value < tmp->value)
				compteur++;
			compare = compare->next;
		}
		tmp->index = compteur;
		tmp = tmp->next;
	}
}
// la fonction calcul détermine le nombre de chunks et la taille de chaque chunk en fonction de la taille de la stack a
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
// la fonction choice décide si on doit faire des rotations vers le haut ou vers le bas pour amener un index spécifique en haut de la stack a
void	choice(int position, int size, t_stack **a, int index, t_stats *stats)
{
	if (position <= size / 2)
	{
		while ((*a)->index != index)
			ra(a, 1, stats);
	}
	else
	{
		while ((*a)->index != index)
			rra(a, 1, stats);
	}
}
// la fonction on_top utilise position_in_stack pour trouver la position d'un index dans la stack a et ensuite utilise choice pour amener cet index en haut de la stack a
void	on_top(int size, t_stack **a, int index, t_stats *stats)
{
	int	pos;

	pos = position_in_stack(*a, index);
	if (pos == -1)
		return ;
	choice(pos, size, a, index, stats);
}
//	la fonction pushb pousse les éléments de la stack a vers la stack b en fonction de leur index,
		en utilisant des chunks pour déterminer quels éléments pousser
void	pushb(t_stack **a, t_stack **b, int start, int end, t_stats *stats)
{
	int	count;
	int	middle;

	count = end - start + 1;
	middle = (start + end) / 2;
	while (*a && count > 0)
	{
		if ((*a)->index >= start && (*a)->index <= end)
		{
			pb(a, b, stats);
			if (*b && (*b)->index < middle)
				rb(b, 1, stats);
			count--;
		}
		else
			ra(a, 1, stats);
	}
}
// la fonction pusha pousse les éléments de la stack b vers la stack a en amenant d'abord le plus grand élément de b en haut de b,
	puis en le poussant vers a
void	pusha(t_stack **a, t_stack **b, t_stats *stats)
{
	int	max;
	int	size;

	while (*b)
	{
		size = stack_size(*b);
		max = biggest_index(*b);
		on_top(size, b, max, stats);
		pa(a, b, stats);
	}
}

// la fonction medium_sort est la fonction principale qui utilise toutes les fonctions précédentes pour trier la stack a en utilisant la stack b comme support
void	sort_medium(t_stack **a, t_stack **b, t_stats *stats)
{
	int (chunk_count);
	int (chunk_size);
	int (start);
	int (end);
	int (i);
	int (size);
	size = stack_size(*a);
	normalisation(*a);
	calcul(size, &chunk_count, &chunk_size);
	start = 0;
	end = chunk_size - 1;
	i = 0;
	while (i < chunk_count)
	{
		if (i == chunk_count - 1)
			end = size - 1;
		pushb(a, b, start, end, stats);
		start += chunk_size;
		end += chunk_size;
		i++;
	}
	pusha(a, b, stats);
}
