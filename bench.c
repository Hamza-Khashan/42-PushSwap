/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aodeh <aodeh@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:20:00 by aodeh             #+#    #+#             */
/*   Updated: 2026/12/06 15:35:09 by aodeh            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	putnbr_err(int n)
{
	char	c;

	if (n >= 10)
		putnbr_err(n / 10);
	c = (n % 10) + '0';
	write(2, &c, 1);
}

static void	print_disorder_err(double disorder)
{
	int	scaled;

	scaled = (int)(disorder * 10000.0 + 0.5);
	write(2, "[bench] disorder: ", 18);
	putnbr_err(scaled / 100);
	write(2, ".", 1);
	if ((scaled % 100) < 10)
		write(2, "0", 1);
	putnbr_err(scaled % 100);
	write(2, "%\n", 2);
}

static void	print_strategy_err(t_bench *b)
{
	write(2, "[bench] strategy: ", 18);
	if (b->mode == STRAT_ADAPTIVE)
		write(2, "Adaptive / ", 11);
	else if (b->mode == STRAT_SIMPLE)
		write(2, "Simple / ", 9);
	else if (b->mode == STRAT_MEDIUM)
		write(2, "Medium / ", 9);
	else
		write(2, "Complex / ", 10);
	if (b->complexity == C_SIMPLE)
		write(2, "O(n^2)\n", 7);
	else if (b->complexity == C_MEDIUM)
		write(2, "O(n√n)\n", 9);
	else
		write(2, "O(n log n)\n", 11);
}

static void	print_op_counts_err(t_bench *b)
{
	write(2, "[bench] sa: ", 12);
	putnbr_err(b->sa);
	write(2, " sb: ", 5);
	putnbr_err(b->sb);
	write(2, " ss: ", 5);
	putnbr_err(b->ss);
	write(2, " pa: ", 5);
	putnbr_err(b->pa);
	write(2, " pb: ", 5);
	putnbr_err(b->pb);
	write(2, "\n[bench] ra: ", 13);
	putnbr_err(b->ra);
	write(2, " rb: ", 5);
	putnbr_err(b->rb);
	write(2, " rr: ", 5);
	putnbr_err(b->rr);
	write(2, " rra: ", 6);
	putnbr_err(b->rra);
	write(2, " rrb: ", 6);
	putnbr_err(b->rrb);
	write(2, " rrr: ", 6);
	putnbr_err(b->rrr);
	write(2, "\n", 1);
}

void	print_bench(t_data *data)
{
	if (!data || !data->bench.enabled)
		return ;
	print_disorder_err(data->bench.disorder);
	print_strategy_err(&data->bench);
	write(2, "[bench] total_ops: ", 19);
	putnbr_err(data->bench.total_ops);
	write(2, "\n", 1);
	print_op_counts_err(&data->bench);
}
