#include "philo.h"


void		cleanup(t_data *data)
{
    int i;
    i = 0;
    pthread_mutex_destroy(&data->sim_mutex);
    pthread_mutex_destroy(&data->print_mutex);
    while (i < data->nb_philos)
    {
        pthread_mutex_destroy(&data->forks[i]);
        i++;
    }
    free(data->forks);
    free(data->philos);
}
int			join_threads(t_data *data)
{
    int i;
    i = 0;

    while (i < data->nb_philos)
    {
        pthread_join(data->philos[i].thread, NULL);
        i++;
    }
    pthread_join(data->monitor_thread, NULL);
    return(0);
}