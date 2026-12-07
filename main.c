/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhashan <hkhashan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 14:08:37 by hkhashan          #+#    #+#             */
/*   Updated: 2026/12/07 14:11:54 by hkhashan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	init_data(t_data *data)
{
	data->a = NULL;
	data->b = NULL;
	data->size_a = 0;
	data->size_b = 0;
	data->bench.enabled = 0;
	data->bench.mode = STRAT_ADAPTIVE;
	data->bench.complexity = C_SIMPLE;
	data->bench.disorder = 0.0;
	data->bench.total_ops = 0;
	data->bench.sa = 0;
	data->bench.sb = 0;
	data->bench.ss = 0;
	data->bench.pa = 0;
	data->bench.pb = 0;
	data->bench.ra = 0;
	data->bench.rb = 0;
	data->bench.rr = 0;
	data->bench.rra = 0;
	data->bench.rrb = 0;
	data->bench.rrr = 0;
}

double	compute_disorder(t_list *stack)
{
	double	mistakes;
	double	total_pairs;
	t_list	*j;

	mistakes = 0;
	total_pairs = 0;
	while (stack)
	{
		j = stack->next;
		while (j)
		{
			total_pairs += 1;
			if (stack->content > j->content)
				mistakes += 1;
			j = j->next;
		}
		stack = stack->next;
	}
	if (total_pairs == 0)
		return (0.0);
	return (mistakes / total_pairs);
}

static void	select_and_sort(t_data *data)
{
	if (data->bench.mode == STRAT_SIMPLE || (data->bench.mode == STRAT_ADAPTIVE
			&& data->bench.disorder < 0.2))
	{
		data->bench.complexity = C_SIMPLE;
		if (!is_sorted(data->a))
			simple_sort(data);
	}
	else if (data->bench.mode == STRAT_MEDIUM
		|| (data->bench.mode == STRAT_ADAPTIVE && data->bench.disorder < 0.5))
	{
		data->bench.complexity = C_MEDIUM;
		if (!is_sorted(data->a))
			chunk_sort(data);
	}
	else
	{
		data->bench.complexity = C_COMPLEX;
		if (!is_sorted(data->a))
			radix_sort(data);
	}
}

static void	run_push_swap(t_data *data)
{
	data->bench.disorder = compute_disorder(data->a);
	select_and_sort(data);
	print_bench(data);
}

int	main(int argc, char **argv)
{
	t_data	data;
	int		status;

	if (argc < 2)
		return (0);
	init_data(&data);
	status = parse_args(argc, argv, &data);
	if (status <= 0)
		return (status < 0);
	run_push_swap(&data);
	free_stack(&data.a);
	free_stack(&data.b);
	return (0);
}
