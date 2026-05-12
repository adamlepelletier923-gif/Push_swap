/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 06:53:46 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/12 11:40:10 by ajlidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>
/*
int	main(int argc, char **argv)
{
	int (i) = 1;
	t_stack *(a) = NULL;
	t_stack *(b) = NULL;
	if (argc == 1)
		return (0);
	while (i < argc)
	{
		push_front(&a, ft_atoi(argv[i]));
		i++;
	}
	medium_sort(&a, &b);
	i = 1;
	while (a)
	{
		printf("%d,", a->value);
		a = a->next;
	}
	return (0);
}*/
double	disorder_metric(t_stack* a)
{
	int		mistakes;
	int		total_pairs;
	t_stack* tmp;
	t_stack* compare;

	mistakes = 0;
	total_pairs = 0;
	tmp = a;
	while (tmp)
	{
		compare = tmp->next;
		while (compare)
		{
			if (tmp->value > compare->value)
				mistakes++;
			total_pairs++;
			compare = compare->next;
		}
		tmp = tmp->next;
	}
	if (total_pairs == 0)
		return (0);
	return ((double)mistakes / total_pairs);
}
// initialise tous les compteurs du benchmark à 0
void    init_stats(t_stats * stats)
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
/*
// détecte les flags (--bench, --medium, etc.)
void    parse_flags(int argc, char** argv,
        int* bench, char** choice)
{
        int     i;

        i = 1;
        while (i < argc)
        {
                if (strcmp(argv[i], "--bench") == 0)
                        *bench = 1;
                if (strcmp(argv[i], "--medium") == 0)
                        *choice = "medium";
                if (strcmp(argv[i], "--simple") == 0)
                        *choice = "simple";
                if (strcmp(argv[i], "--complex") == 0)
                        *choice = "complex";
                i++;
        }
}
*/
// construit la stack a avec les arguments numériques
/*void    build_stack(int argc, char** argv, t_stack** a)
{
        int     i;

        i = argc - 1;
        while (i > 0)
        {
                if (argv[i][0] != '-')
                        push_front(a, ft_atoi(argv[i]));
                i--;
        }
}*/
// choisit l'algorithme à utiliser
void    choose_algo(t_stack** a, t_stack** b,
        char* choice, double disorder,
        t_stats* stats)
{
        if (strcmp(choice, "simple") == 0)
                sort_simple(a, b, stats);
        else if (strcmp(choice, "medium") == 0)
                medium_sort(a, b, stats);
        else if (strcmp(choice, "complex") == 0)
                complex_sort(a, b, stats);
        else
        {
                if (disorder < 0.2)
                        sort_simple(a, b, stats);
                else if (disorder < 0.5)
                        medium_sort(a, b, stats);
                else
                        complex_sort(a, b, stats);
        }
}
/*
// affiche les statistiques du benchmark sur stderr
void    print_bench(double disorder,
        char* choice, t_stats stats)
{
        fprintf(stderr,
                "[bench] disorder: %.2f%%\n",
                disorder * 100);
        if (strcmp(choice, "simple") == 0)
                fprintf(stderr,
                        "[bench] strategy: Simple / O(n²)\n");
        else if (strcmp(choice, "medium") == 0)
                fprintf(stderr,
                        "[bench] strategy: Medium / O(n√n)\n");
        else if (strcmp(choice, "complex") == 0)
                fprintf(stderr,
                        "[bench] strategy: Complex / O(n log n)\n");
        else
                fprintf(stderr,
                        "[bench] strategy: Adaptive\n");
        fprintf(stderr,
                "[bench] total_ops: %d\n",
                stats.total);
        fprintf(stderr,
                "[bench] sa: %d sb: %d ss: %d "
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
}*/
// calcul le taux de désordre de la stack a
int     main(int argc, char** argv)
{
        t_stack* a;
        t_stack* b;
        t_stats stats;
        double  disorder;
        char* choice;
        int             bench;

        a = NULL;
        b = NULL;
        bench = 0;
        choice = "adaptive";
        init_stats(&stats);
        if (argc == 1)
                return (0);
        parse_flags(argc, argv, &bench, &choice);
        build_stack(argc, argv, &a);
        disorder = disorder_metric(a);
        if (!is_sorted(a))
                choose_algo(&a, &b, choice, disorder, &stats);
        if (bench)
                print_bench(disorder, choice, stats);
        free_stack(a);
        free_stack(b);
        return (0);
}
