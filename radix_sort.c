/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aodeh <aodeh@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:05:00 by hkhashan          #+#    #+#             */
/*   Updated: 2026/12/05 13:52:49 by aodeh            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_max_bits(t_data *data)
{
	int	max_num;
	int	max_bits;

	max_num = data->size_a - 1;
	max_bits = 0;
	while ((max_num >> max_bits) != 0)
		max_bits++;
	return (max_bits);
}

static void	radix_pass(t_data *data, int bit)
{
	int	i;
	int	size;

	i = 0;
	size = data->size_a;
	while (i < size)
	{
		if (((data->a->index >> bit) & 1) == 1)
			op_ra(data, 1);
		else
			op_pb(data, 1);
		i++;
	}
	while (data->size_b > 0)
		op_pa(data, 1);
}

void	radix_sort(t_data *data)
{
	int	bit;
	int	max_bits;

	if (!data || data->size_a < 2 || is_sorted(data->a))
		return ;
	if (data->size_a <= 5)
		return (simple_sort(data));
	assign_index(data->a);
	max_bits = get_max_bits(data);
	bit = 0;
	while (bit < max_bits && !is_sorted(data->a))
	{
		radix_pass(data, bit);
		bit++;
	}
}
