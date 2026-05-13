/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 06:53:46 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/13 10:54:52 by ajlidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// initialise tous les compteurs du benchmark à 0
static void	init_stats(t_stats *stats, t_args *args)
{
	stats->bench = args->bench;
	stats->ra_count = 0;
	stats->rb_count = 0;
	stats->rr_count = 0;
	stats->rrr_count = 0;
	stats->rra_count = 0;
	stats->rrb_count = 0;
	stats->pa_count = 0;
	stats->pb_count = 0;
	stats->sa_count = 0;
	stats->sb_count = 0;
	stats->ss_count = 0;
	stats->total = 0;
}

// construit la stack a avec les arguments numériques
int	build_stack(t_args *args, t_stack **a)
{
	int	i;

	i = args->count;
	while (i > 0 && !push_front(a, args->nums[i - 1]))
		i--;
	return (i > 0);
}

// choisit l'algorithme à utiliser
int	choose_algo(t_stack **a, t_stack **b, t_args *args,
		t_stats *stats)
{
	if (args->strategy == SIMPLE)
		sort_simple(a, b, stats);
	else if (args->strategy == MEDIUM)
		sort_medium(a, b, stats);
	else if (args->strategy == COMPLEX)
		return (sort_complex(a, b, stats));
	else
	{
		if (args->disorder < 0.2)
			sort_simple(a, b, stats);
		else if (args->disorder < 0.5)
			sort_medium(a, b, stats);
		else
			return (sort_complex(a, b, stats));
	}
	return (0);
}

// affiche les statistiques du benchmark sur stderr
void	print_bench(t_args *args, t_stats stats)
{
	fprintf(stderr, "[bench] disorder: %.2f%%\n", args->disorder * 100);
	if (args->strategy == SIMPLE)
		fprintf(stderr, "[bench] strategy: Simple / O(n²)\n");
	else if (args->strategy == MEDIUM)
		fprintf(stderr, "[bench] strategy: Medium / O(n√n)\n");
	else if (args->strategy == COMPLEX)
		fprintf(stderr, "[bench] strategy: Complex / O(n log n)\n");
	else
	{
		if (args->disorder < 0.2)
			fprintf(stderr,
				"[bench] strategy: Adaptive / O(n2)\n");
		else if (args->disorder < 0.5)
			fprintf(stderr,
				"[bench] strategy: Adaptive / O(nsqrt(n))\n");
		else
			fprintf(stderr,
				"[bench] strategy: Adaptive / O(n log n)\n");
	}
	fprintf(stderr, "[bench] total_ops: %d\n", stats.total);
	fprintf(stderr, "[bench] sa: %d sb: %d ss: %d pa: %d pb: %d "
		"ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d\n",
		stats.sa_count, stats.sb_count, stats.ss_count,
		stats.pa_count, stats.pb_count, stats.ra_count, stats.rb_count,
		stats.rr_count, stats.rra_count, stats.rrb_count, stats.rrr_count);
}

// calcul le taux de désordre de la stack a
int	main(int argc, char **argv)
{
	t_stack	*a;
	t_stack	*b;
	t_stats	stats;

	t_args *(args) = malloc(sizeof(t_args));
	if (!args)
		return (0);
	init_args(args);
	a = NULL;
	b = NULL;
	if (argc == 1)
		return (free(args), 0);
	set_args_count(argc, argv, args);
	init_stats(&stats, args);
	if (fill_nums(argc, argv, args) - build_stack(args, &a))
		return (free(args->nums), free(args), 0);
	disorder_metric(a, args);
	if (!is_sorted(a))
		if (choose_algo(&a, &b, args, &stats))
			return (free_stack(&a), free_stack(&b),
				free(args->nums), free(args), 0);
	if (args->bench)
		print_bench(args, stats);
	(free_stack(&a), free_stack(&b), free(args->nums), free(args));
	return (0);
}
