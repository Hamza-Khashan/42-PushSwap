/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aodeh <aodeh@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:23:21 by aodeh             #+#    #+#             */
/*   Updated: 2026/12/05 14:05:51 by aodeh            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	ft_strcmp(const char *s1, const char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

static int	parse_flag(char *arg, t_data *data)
{
	if (!ft_strcmp(arg, "--bench"))
		data->bench.enabled = 1;
	else if (!ft_strcmp(arg, "--simple"))
		data->bench.mode = STRAT_SIMPLE;
	else if (!ft_strcmp(arg, "--medium"))
		data->bench.mode = STRAT_MEDIUM;
	else if (!ft_strcmp(arg, "--complex"))
		data->bench.mode = STRAT_COMPLEX;
	else if (!ft_strcmp(arg, "--adaptive"))
		data->bench.mode = STRAT_ADAPTIVE;
	else
		return (0);
	return (1);
}

static int	add_arg_node(char *arg, t_data *data, int *error)
{
	int		val;
	t_list	*node;

	val = ft_atoi(arg, error);
	if (*error || has_duplicate(data->a, val))
		return (*error = 1, 0);
	node = ft_lstnew(val);
	if (!node)
		return (*error = 1, 0);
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
	int		i;
	int		error;

	i = 1;
	error = 0;
	while (i < argc && parse_flag(argv[i], data))
		i++;
	if (i == argc)
		return (0);
	if (argc - i == 1)
	{
		arr = ft_split(argv[i], ' ');
		create_list(arr, data, 0, &error);
		free_split(arr);
	}
	else
		create_list(argv, data, i, &error);
	if (error)
		return (free_stack(&data->a), write(2, "Error\n", 6), -1);
	return (1);
}
