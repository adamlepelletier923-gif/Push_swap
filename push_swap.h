/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 06:37:41 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/13 10:44:28 by ajlidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <limits.h>
# include <stddef.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

typedef struct s_chunk
{
	int				start;
	int				end;
}					t_chunk;

typedef struct s_choice
{
	int				position;
	int				size;
	int				index;
}					t_choice;

typedef struct s_stack
{
	struct s_stack	*next;
	int				value;
	int				index;
}					t_stack;

typedef enum e_strategy
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}					t_strategy;

typedef struct s_args
{
	int				*nums;
	int				count;
	t_strategy		strategy;
	int				bench;
	double			disorder;
}					t_args;

typedef struct s_stats
{
	int				bench;
	int				ra_count;
	int				rb_count;
	int				rra_count;
	int				rrb_count;
	int				pa_count;
	int				pb_count;
	int				sa_count;
	int				sb_count;
	int				ss_count;
	int				rr_count;
	int				rrr_count;
	int				total;
}					t_stats;

/* simple_algo.c */

void				sort_simple(t_stack **a, t_stack **b, t_stats *stats);

void				sort_two(t_stack **a, t_stats *stats);
void				sort_three(t_stack **a, t_stats *stats);

/* medium_algo.c */

void				sort_medium(t_stack **a, t_stack **b, t_stats *stats);

/* complexe_algo.c */

int					sort_complex(t_stack **a, t_stack **b, t_stats *stats);

/* push.c */

void				pa(t_stack **a, t_stack **b, t_stats *stats);
void				pb(t_stack **a, t_stack **b, t_stats *stats);

/* swap.c */

void				sa(t_stack **a, int print, t_stats *stats);
void				sb(t_stack **b, int print, t_stats *stats);
void				ss(t_stack **a, t_stack **b, t_stats *stats);

/* rotations.c */

void				ra(t_stack **a, int print, t_stats *stats);
void				rb(t_stack **b, int print, t_stats *stats);
void				rr(t_stack **a, t_stack **b, t_stats *stats);

/* rrotations.c */

void				rra(t_stack **a, int print, t_stats *stats);
void				rrb(t_stack **b, int print, t_stats *stats);
void				rrr(t_stack **a, t_stack **b, t_stats *stats);

/* utils.c */

int					stack_size(t_stack *s);
int					is_sorted(t_stack *a);
int					ft_atoi(const char *nptr);
int					push_front(t_stack **s, int val);

void				free_stack(t_stack **s);

/* fill_nums.c */

int					fill_nums(int argc, char **argv, t_args *args);

/* args_managment.c */

void				disorder_metric(t_stack *a, t_args *args);
void				init_args(t_args *args);
void				set_args_count(int argc, char **argv, t_args *args);

/* medium_utils.c */

int					inside(int index, int start, int end);
int					biggest_index(t_stack *b);
int					position_in_stack(t_stack *a, int index);

void				calcul(int size, int *chunk_count, int *chunk_size);

/* medium_rotate.c */

void				choice(t_choice move, t_stack **a, t_stats *stats);
void				on_top(int size, t_stack **a, int index, t_stats *stats);

/* medium_push.c */

void				pusha(t_stack **a, t_stack **b, t_stats *stats);
void				pushb(t_stack **a, t_stack **b, t_chunk chunk,
						t_stats *stats);

#endif
