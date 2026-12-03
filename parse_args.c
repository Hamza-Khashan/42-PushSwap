/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aodeh <aodeh@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:20:00 by hkhashan          #+#    #+#             */
/*   Updated: 2026/12/03 17:08:00 by aodeh            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	add_arg_node(char *arg, t_data *data, int *error)
{
	int		val;
	t_list	*node;

	val = ft_atoi(arg, error);
	if (*error || has_duplicate(data->a, val))
	{
		*error = 1;
		return (0);
	}
	node = ft_lstnew(val);
	if (!node)
	{
		*error = 1;
		return (0);
	}
	ft_lstadd_back(&data->a, node);
	data->size_a++;
	return (1);
}

static void	create_list(char **args, t_data *data, int i, int *error)
{
	if (!args || !args[i])
	{
		*error = 1;
		return ;
	}
	while (args[i])
	{
		if (!add_arg_node(args[i], data, error))
			return ;
		i++;
	}
}

int	parse_args(int argc, char **argv, t_data *data)
{
	char	**arr;
	int		error;

	arr = NULL;
	error = 0;
	if (argc == 2)
	{
		arr = ft_split(argv[1], ' ');
		create_list(arr, data, 0, &error);
		free_split(arr);
	}
	else
		create_list(argv, data, 1, &error);
	if (error)
	{
		free_stack(&data->a);
		write(2, "Error\n", 6);
		return (0);
	}
	return (1);
}
