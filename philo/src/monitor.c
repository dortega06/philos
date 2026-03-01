/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dortega- <dortega-@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 12:11:32 by dortega-          #+#    #+#             */
/*   Updated: 2026/01/24 15:40:20 by dortega-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

static bool	check_death(t_table *table)
{
	int		i;
	long	time_since_meal;
	long	now;

	i = -1;
	while (++i < table->philo_nbr)
	{
		pthread_mutex_lock(&table->philos[i].meal_mutex);
		now = get_time();
		time_since_meal = now - table->philos[i].last_meal_time;
		pthread_mutex_unlock(&table->philos[i].meal_mutex);
		if (time_since_meal >= table->time2die)
		{
			printf(RED"%ld %d died\n"RESET,
				(now - table->start_simulation) / 1000,
				table->philos[i].id);
			set_bool(&table->table_mutex, &table->end_simulation, true);
			return (true);
		}
	}
	return (false);
}

static bool	check_all_full(t_table *table)
{
	int	i;
	int	full_count;

	if (table->nbr_limits_meals == -1)
		return (false);
	i = -1;
	full_count = 0;
	while (++i < table->philo_nbr)
	{
		pthread_mutex_lock(&table->table_mutex);
		if (table->philos[i]. full)
			full_count++;
		pthread_mutex_unlock(&table->table_mutex);
	}
	if (full_count == table->philo_nbr)
	{
		set_bool(&table->table_mutex, &table->end_simulation, true);
		return (true);
	}
	return (false);
}

void	monitor(t_table *table)
{
	while (!get_bool(&table->table_mutex, &table->end_simulation))
	{
		if (check_death(table) || check_all_full(table))
			break ;
		usleep(100);
	}
}
