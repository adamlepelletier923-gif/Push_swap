#include "push_swap.h"
/*
typedef struct s_stack
{
	int value;
	int index;
	struct s_stack *next;
} t_stack;*/
//la normalisation de chaque index
void normalisation(t_stack *a)
{
	int compteur = 0;
	t_stack *tmp;
	t_stack *compare;
	tmp = a;
	while (tmp != NULL)
	{
		compare = a;
		while (compare != NULL)
		{
			if( compare->value < tmp->value)
				compteur++;
			compare = compare->next;
		}
		tmp->index = compteur;
		tmp = tmp->next;
	}
}
// trouver le plus index 
int biggest_index(t_stack *b)
{
	t_stack *tmp;
	int max;

	tmp = b;
	max = tmp->index;
	while(tmp)
	{
		if(tmp->index > max)
			max = tmp->index;
		tmp = tmp->next;
	}
	return (max);
}
// decide combien de chunks utiliser
int racinechunks(size_t taille)
{
	int i = 1;

	if(taille<2)
		return(1);
	while ( i * i < taille )
	{
		i++;
	}
	return (i);
}
//savoir si un element actuel appartient au chunk actuel
int inside(int i, int start, int end)
{
	if ( i >= start && i <= end )
		return 1;
	return (0);
}
// savoir ou se trouve un element dans la pile
int position_in_stack(t_stack **a, int index)
{
	t_stack *tmp;
	int position;

	tmp = *a;
	position = 0;
	while(tmp)
	{
		if( tmp->index == index )
			return position;
		tmp = tmp->next;
		position ++;
	}
		return -1;
}
// fait la rotation
void choice (int position_in_stack, int size, t_stack **a,int index)
{
	if ( *a == NULL )
		return;
	if(position_in_stack <= size / 2)
	{
		while((*a)->index != index)
			ra(a,1);
	}
	else
	{
		while((*a)->index != index)
			rra(a,1);
	}
}
//le met au sommet
void on_top(int size, t_stack **a, int index)
{
	int pos;
	pos = position_in_stack(a,index);
	if (pos == -1)
		return;
	choice(pos,size,a,index);
}
//calcul le nbr de chunk et de place a l'interieur
void calcul(int sizestack, int *chunksize, int *chunkcount)
{
	*chunkcount = racinechunks(sizestack);
	*chunksize = sizestack / *chunkcount;
}
//sert a push un chunk dans b
void pushb(t_stack **a, t_stack **b, int start, int end)
{
	t_stack *tmp;
	tmp = *a;
	while(tmp)
	{
		if(inside(tmp->index,start,end))
		{
			on_top(stack_size(*a),a,tmp->index);
			pb(a,b);
			tmp = *a;
		}
		else	
			tmp = tmp->next;
	}
}
// push le plus grand index vers a 
void	pusha(t_stack **a, t_stack **b)
{
	int max;

	while (*b)
	{
		max = biggest_index(*b);
		on_top(stack_size(*b),b,max);
		pa(a,b);
	}
}
// fct principal 
void	medium_sort(t_stack **a, t_stack **b)
{
	int chunk_count;
	int chunk_size;
	int start;
	int end;
	int i;
	int size;

	size = stack_size(*a);
	normalisation(*a);
	calcul(size, &chunk_count, &chunk_size);
	start = 0;
	end = chunk_size - 1;
	i = 0;
	while( i < chunk_count )
	{
		pushb(a,b,start,end);
		start += chunk_size;
		end += chunk_size;
		i++;
	}
	pusha(a, b);
}
