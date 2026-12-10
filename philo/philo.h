#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <pthread.h>
# include <unistd.h>
# include <sys/time.h>

struct	s_data;

typedef struct s_philo
{
	int				id;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	long long		last_meal_time;
	int				meals_eaten;
	struct s_data	*data;
}	t_philo;

typedef struct s_data
{
	int				nb_philos;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				must_eat;
	int				sim_running;
	long long		start_time;
	pthread_mutex_t	sim_mutex;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	*forks;
	pthread_t monitor_thread;
	t_philo			*philos;
}	t_data;

// parse_args.c
int			parse_args(int ac, char **av, t_data *data);
int			is_valid_number(char *str);
int			check_values(int argc, char **argv);
int			check_positive_values(int argc, char **argv);

// init.c
int			init_data(t_data *data);
int			init_forks(t_data *data);
int			init_philos(t_data *data);
int			start_simulation(t_data *data);

// philo_routine.c
void		*philo_routine(void *arg);

// actions.c
void		philo_eat(t_philo *philo);
void		philo_sleep(t_philo *philo);
void		philo_think(t_philo *philo);
int			take_forks(t_philo *philo);
void		release_forks(t_philo *philo);

// monitor.c
void		*monitor_routine(void *arg);
void			check_death(t_data *data);
void			check_all_ate(t_data *data);

// utils.c
long long	get_time(void);
void		ft_usleep(long long ms);
void		print_status(t_philo *philo, char *status);
int			is_sim_running(t_data *data);
int			ft_atoi(const char *str);

// cleanup.c
void		cleanup(t_data *data);
int			join_threads(t_data *data);

#endif
