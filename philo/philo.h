/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dortega- <dortega-@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 12:15:12 by dortega-          #+#    #+#             */
/*   Updated: 2026/01/24 14:30:16 by dortega-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <pthread.h>
# include <sys/time.h>
# include <limits.h>
# include <stdbool.h>

# define RESET   "\033[0m"
# define RED     "\033[31m"
# define GREEN   "\033[32m"
# define YELLOW  "\033[33m"
# define BLUE    "\033[34m"
# define MAGENTA "\033[35m"
# define CYAN    "\033[36m"
# define WHITE   "\033[37m"

// Bright colors
# define BRED    "\033[91m"
# define BGREEN  "\033[92m"
# define BYELLOW "\033[93m"
# define BBLUE   "\033[94m"
# define BMAGENTA "\033[95m"
# define BCYAN   "\033[96m"

typedef pthread_mutex_t	t_mtx;
typedef struct s_philo	t_philo;

typedef struct s_fork
{
	t_mtx	fork;
	int		fork_id;
}	t_fork;

typedef struct s_table
{
	long	philo_nbr;
	long	time2die;
	long	time2eat;
	long	time2sleep;
	long	nbr_limits_meals;
	long	start_simulation;
	bool	end_simulation;
	bool	all_threads_ready;
	t_mtx	table_mutex;
	t_fork	*forks;
	t_philo	*philos;
}	t_table;

typedef struct s_philo
{
	int				id;
	long			meals_count;
	bool			full;
	long			last_meal_time;
	pthread_mutex_t	meal_mutex;
	t_fork			*first_fork;
	t_fork			*second_fork;
	pthread_t		thread_id;
	t_table			*table;
}	t_philo;

/******************************************************************************/
/*                                 Parser                                     */
/******************************************************************************/
void	parse_input(t_table *table, char **av);

/******************************************************************************/
/*                              Init Functions                                */
/******************************************************************************/
void	data_init(t_table *table);

/******************************************************************************/
/*                              Dinner Functions                              */
/******************************************************************************/
void	dinner_start(t_table *table);
void	*dinner_simulation(void *data);

/******************************************************************************/
/*                              Monitor Functions                             */
/******************************************************************************/
void	monitor(t_table *table);

/******************************************************************************/
/*                                  Utils                                     */
/******************************************************************************/
long	get_time(void);
void	ft_usleep(long usec);
void	wait_all_threads(t_table *table);
bool	get_bool(t_mtx *mutex, bool *value);
void	set_bool(t_mtx *mutex, bool *dest, bool value);

/******************************************************************************/
/*                                  Error                                     */
/******************************************************************************/
void	error_exit(const char *msg);
void	safe_print(t_table *table, int philo_id, const char *msg,
			const char *color);
long	calculate_thinking_time(t_table *table);
#endif
