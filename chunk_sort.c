/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+        
	+:+     */
/*   By: hkhashan <hkhashan@student.42.fr>          +#+  +:+      
	+#+        */
/*                                                +#+#+#+#+#+  
	+#+           */
/*   Created: 2026/12/03 14:04:19 by hkhashan          #+#    #+#             */
/*   Updated: 2026/12/03 14:04:19 by hkhashan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"


static int	get_max_pos(t_list *stack, int max_idx)
{
	int pos;

	pos = 0;
	while (stack)
	{
		if (stack->index == max_idx)
			return (pos);
		pos++;
		stack = stack->next;
	}
	return (-1);
}

static void	push_to_b(t_data *ps, int range)
{
	int i;

	i = 0;
	while (ps->a)
	{
		if (ps->a->index <= i)
		{
			op_pb(ps, 1);
			op_rb(ps, 1);
			i++;
		}
		else if (ps->a->index <= i + range)
		{
			op_pb(ps, 1);
			i++;
		}
		else
			op_ra(ps, 1);
	}
}

static void	push_back_to_a(t_data *ps)
{
	int pos;

	while (ps->b)
	{
		pos = get_max_pos(ps->b, ps->size_b - 1);
		if (pos <= ps->size_b / 2)
		{
			while (ps->b->index != ps->size_b - 1)
				op_rb(ps, 1);
		}
		else
		{
			while (ps->b->index != ps->size_b - 1)
				op_rrb(ps, 1);
		}
		op_pa(ps, 1);
	}
}

void	chunk_sort(t_data *ps)
{
	int range;

	if (!ps || ps->size_a < 2 || is_sorted(ps->a))
		return ;
	if (ps->size_a <= 100)
		range = 15;
	else
		range = 35;
	assign_index(ps->a);
	push_to_b(ps, range);
	push_back_to_a(ps);
}