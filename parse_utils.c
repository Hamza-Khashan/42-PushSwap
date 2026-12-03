/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aodeh <aodeh@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:20:00 by hkhashan          #+#    #+#             */
/*   Updated: 2026/12/03 15:25:42 by aodeh            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	has_duplicate(t_list *stack, int num)
{
	while (stack)
	{
		if (stack->content == num)
			return (1);
		stack = stack->next;
	}
	return (0);
}

static int	parse_sign(const char *nptr, int *i)
{
	int	sign;

	sign = 1;
	while (nptr[*i] == ' ' || (nptr[*i] >= 9 && nptr[*i] <= 13))
		(*i)++;
	if (nptr[*i] == '-' || nptr[*i] == '+')
	{
		if (nptr[*i] == '-')
			sign = -1;
		(*i)++;
	}
	return (sign);
}

int	ft_atoi(const char *nptr, int *error)
{
	int		i;
	int		sign;
	long	num;

	i = 0;
	num = 0;
	sign = parse_sign(nptr, &i);
	if (!nptr[i] || nptr[i] < '0' || nptr[i] > '9')
		return (*error = 1, 0);
	while (nptr[i])
	{
		if (nptr[i] < '0' || nptr[i] > '9')
			return (*error = 1, 0);
		num = (num * 10) + (nptr[i] - '0');
		if ((num * sign) > INT_MAX || (num * sign) < INT_MIN)
			return (*error = 1, 0);
		i++;
	}
	return ((int)num * sign);
}

void	free_split(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}
