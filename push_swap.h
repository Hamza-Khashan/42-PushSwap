/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aodeh <aodeh@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 14:05:01 by hkhashan          #+#    #+#             */
/*   Updated: 2026/12/05 13:35:17 by aodeh            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <limits.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

typedef enum e_strategy
{
	STRAT_ADAPTIVE,
	STRAT_SIMPLE,
	STRAT_MEDIUM,
	STRAT_COMPLEX
}					t_strategy;

typedef enum e_complexity
{
	C_SIMPLE,
	C_MEDIUM,
	C_COMPLEX
}					t_complexity;

typedef struct s_list
{
	int				content;
	int				index;
	struct s_list	*next;
}					t_list;

typedef struct s_bench
{
	int				enabled;
	t_strategy		mode;
	t_complexity	complexity;
	double			disorder;
	int				total_ops;
	int				sa;
	int				sb;
	int				ss;
	int				pa;
	int				pb;
	int				ra;
	int				rb;
	int				rr;
	int				rra;
	int				rrb;
	int				rrr;
}					t_bench;

typedef struct s_data
{
	t_list			*a;
	t_list			*b;
	int				size_a;
	int				size_b;
	t_bench			bench;
}					t_data;

void				print_bench(t_data *data);

void				assign_index(t_list *stack_a);
void				chunk_sort(t_data *ps);
void				radix_sort(t_data *data);
int					ft_lstsize(t_list *lst);
int					is_sorted(t_list *stack);
void				simple_sort(t_data *data);
double				compute_disorder(t_list *stack);
int					parse_args(int argc, char **argv, t_data *data);
int					has_duplicate(t_list *stack, int num);
int					ft_atoi(const char *nptr, int *error);
void				free_split(char **arr);
void				free_stack(t_list **stack);

t_list				*ft_lstnew(int content);
void				ft_lstadd_back(t_list **lst, t_list *new);
void				swap(t_list **lst);
void				rotate(t_list **lst);
void				rev_rotate(t_list **lst);
char				**ft_split(char const *s, char c);
int					get_min_pos(t_list *stack);
void				move_min_to_top(t_data *data);
void				sort_three(t_data *data);
void				sort_five(t_data *data);
void				op_pa(t_data *ps, int print);
void				op_pb(t_data *ps, int print);
void				op_sb(t_data *ps, int print);
void				op_sa(t_data *ps, int print);
void				op_ss(t_data *ps, int print);
void				op_ra(t_data *ps, int print);
void				op_rb(t_data *ps, int print);
void				op_rr(t_data *ps, int print);
void				op_rra(t_data *ps, int print);
void				op_rrb(t_data *ps, int print);
void				op_rrr(t_data *ps, int print);

#endif