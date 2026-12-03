/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_primitives.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aodeh <aodeh@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:20:00 by hkhashan          #+#    #+#             */
/*   Updated: 2026/12/03 15:25:31 by aodeh            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	swap(t_list **lst)
{
	t_list	*first_node;
	t_list	*second_node;

	if (!lst || !*lst || !(*lst)->next)
		return ;
	first_node = *lst;
	second_node = (*lst)->next;
	(*lst) = second_node;
	first_node->next = second_node->next;
	(*lst)->next = first_node;
}

void	rotate(t_list **lst)
{
	t_list	*last_node;
	t_list	*first_node;

	if (!lst || !*lst || !(*lst)->next)
		return ;
	last_node = *lst;
	first_node = *lst;
	while (last_node->next != NULL)
		last_node = last_node->next;
	last_node->next = first_node;
	*lst = (*lst)->next;
	first_node->next = NULL;
}

void	rev_rotate(t_list **lst)
{
	t_list	*last_node;
	t_list	*prev_last;

	if (!lst || !*lst || !(*lst)->next)
		return ;
	prev_last = *lst;
	while (prev_last->next->next != NULL)
		prev_last = prev_last->next;
	last_node = prev_last->next;
	prev_last->next = NULL;
	last_node->next = *lst;
	*lst = last_node;
}
