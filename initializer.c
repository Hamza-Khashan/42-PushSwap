/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initializer.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhashan <hkhashan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:02:36 by hkhashan          #+#    #+#             */
/*   Updated: 2026/12/03 14:03:19 by hkhashan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	assign_index(t_list *stack_a)
{
	t_list	*curr;
	t_list	*comp;
	int		count;

	curr = stack_a;
	while (curr)
	{
		count = 0;
		comp = stack_a;
		while (comp)
		{
			if (comp->content < curr->content)
				count++;
			comp = comp->next;
		}
		curr->index = count;
		curr = curr->next;
	}
}
