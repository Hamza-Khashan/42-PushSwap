/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aodeh <aodeh@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:05:00 by hkhashan          #+#    #+#             */
/*   Updated: 2026/12/09 07:35:00 by aodeh            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void msd_b(t_data *data, int count, int bit);

static void restore_stack(t_data *data, int count, int is_a)
{
	if (is_a && count < data->size_a)
	{
		while (count-- > 0)
			op_rra(data, 1);
	}
	else if (!is_a && count < data->size_b)
	{
		while (count-- > 0)
			op_rrb(data, 1);
	}
}

static void push_small_b(t_data *data, int count)
{
	if (count == 2 && data->b->index < data->b->next->index)
		op_sb(data, 1);
	while (count-- > 0)
		op_pa(data, 1);
}

static void msd_a(t_data *data, int count, int bit)
{
	int i;
	int zeros;

	if (count == 2 && data->a->index > data->a->next->index)
		op_sa(data, 1);
	if (count <= 2 || bit < 0)
		return;
	i = -1;
	zeros = 0;
	while (++i < count)
	{
		if (((data->a->index >> bit) & 1) == 0)
		{
			op_pb(data, 1);
			zeros++;
		}
		else
			op_ra(data, 1);
	}
	restore_stack(data, count - zeros, 1);
	msd_a(data, count - zeros, bit - 1);
	msd_b(data, zeros, bit - 1);
}

static void msd_b(t_data *data, int count, int bit)
{
	int i;
	int ones;

	if (count <= 2 || bit < 0)
		return (push_small_b(data, count));
	i = -1;
	ones = 0;
	while (++i < count)
	{
		if (((data->b->index >> bit) & 1) == 1)
		{
			op_pa(data, 1);
			ones++;
		}
		else
			op_rb(data, 1);
	}
	restore_stack(data, count - ones, 0);
	msd_a(data, ones, bit - 1);
	msd_b(data, count - ones, bit - 1);
}

void radix_sort(t_data *data)
{
	int max_num;
	int max_bits;

	if (!data || data->size_a < 2 || is_sorted(data->a))
		return;
	assign_index(data->a);
	max_num = data->size_a - 1;
	max_bits = 0;
	while ((max_num >> max_bits) != 0)
		max_bits++;
	msd_a(data, data->size_a, max_bits - 1);
}
