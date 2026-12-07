/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aodeh <aodeh@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:20:00 by hkhashan          #+#    #+#             */
/*   Updated: 2026/12/06 18:08:18 by aodeh            ###   ########.fr       */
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

static int	scan_num(const char *nptr, int *i, int sign, int *error)
{
	long	num;
	long	val;

	num = 0;
	while (nptr[*i])
	{
		if (nptr[*i] < '0' || nptr[*i] > '9')
		{
			*error = 1;
			return (0);
		}
		num = (num * 10) + (nptr[*i] - '0');
		val = num * sign;
		if (val > INT_MAX || val < INT_MIN)
		{
			*error = 1;
			return (0);
		}
		(*i)++;
	}
	return ((int)val);
}

int	ft_atoi(const char *nptr, int *error)
{
	int	i;
	int	sign;

	i = 0;
	*error = 0;
	sign = parse_sign(nptr, &i);
	if (!nptr[i] || nptr[i] < '0' || nptr[i] > '9')
	{
		*error = 1;
		return (0);
	}
	return (scan_num(nptr, &i, sign, error));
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
