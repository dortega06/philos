/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dortega- <dortega-@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 12:06:43 by dortega-          #+#    #+#             */
/*   Updated: 2026/01/21 12:07:37 by dortega-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

static void	forks_init(t_table *table)
{
	int	i;

	i = -1;
	while (++i < table->philo_nbr)
	{
		pthread_mutex_init(&table->forks[i].fork, NULL);
		table->forks[i].fork_id = i;
	}
}

static void	assign_forks(t_philo *philo, t_fork *forks, int i)
{
	int	n;

	n = philo->table->philo_nbr;
	philo->first_fork = &forks[i];
	philo->second_fork = &forks[(i + 1) % n];
}

static void	philo_init(t_table *table)
{
	int		i;
	t_philo	*philo;

	i = -1;
	while (++i < table->philo_nbr)
	{
		philo = &table->philos[i];
		philo->id = i + 1;
		philo->full = false;
		philo->meals_count = 0;
		philo->last_meal_time = 0;
		philo->table = table;
		pthread_mutex_init(&philo->meal_mutex, NULL);
		assign_forks(philo, table->forks, i);
	}
}

void	data_init(t_table *table)
{
	table->end_simulation = false;
	table->all_threads_ready = false;
	table->philos = malloc(sizeof(t_philo) * table->philo_nbr);
	if (!table->philos)
		return ;
	table->forks = malloc(sizeof(t_fork) * table->philo_nbr);
	if (!table->forks)
	{
		free(table->philos);
		return ;
	}
	pthread_mutex_init(&table->table_mutex, NULL);
	forks_init(table);
	philo_init(table);
}
