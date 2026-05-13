/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 06:53:46 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/13 08:59:56 by ajlidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// initialise tous les compteurs du benchmark à 0
void	init_stats(t_stats *stats)
{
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
void	build_stack(int argc, char **argv, t_stack **a)
{
	int	i;

	i = argc - 1;
	while (i > 0)
	{
		if (argv[i][0] != '-')
			push_front(a, ft_atoi(argv[i]));
		i--;
	}
}

// choisit l'algorithme à utiliser
void	choose_algo(t_stack **a, t_stack **b, t_args *args,
		t_stats *stats)
{
	if (args->strategy == SIMPLE)
		sort_simple(a, b, stats);
	else if (args->strategy == MEDIUM)
		sort_medium(a, b, stats);
	else if (args->strategy == COMPLEX)
		sort_complex(a, b, stats);
	else
	{
		if (args->disorder < 0.2)
			sort_simple(a, b, stats);
		else if (args->disorder < 0.5)
			sort_medium(a, b, stats);
		else
			sort_complex(a, b, stats);
	}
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
	fprintf(stderr, "[bench] sa: %d sb: %d ss: %d "
		"pa: %d pb: %d "
		"ra: %d rb: %d rr: %d "
		"rra: %d rrb: %d rrr: %d\n",
		stats.sa_count,
		stats.sb_count,
		stats.ss_count,
		stats.pa_count,
		stats.pb_count,
		stats.ra_count,
		stats.rb_count,
		stats.rr_count,
		stats.rra_count,
		stats.rrb_count,
		stats.rrr_count);
}

// calcul le taux de désordre de la stack a
int	main(int argc, char **argv)
{
	t_stack	*a;
	t_stack	*b;
	t_stats	stats;

	t_args *(args) = malloc(sizeof(t_args));
	a = NULL;
	b = NULL;
	init_stats(&stats);
	if (argc == 1)
		return (0);
	set_args_count(argc, argv, args);
	if (fill_nums(argc, argv, args))
		return (1);
	build_stack(argc, argv, &a);
	disorder_metric(a, args);
	if (!is_sorted(a))
		choose_algo(&a, &b, args, &stats);
	if (args->bench)
		print_bench(args, stats);
	free_stack(&a);
	free_stack(&b);
	return (0);
}
