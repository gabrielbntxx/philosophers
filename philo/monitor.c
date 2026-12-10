#include "philo.h"

void check_death(t_data *data)
{
    int i;
    i = 0;
    while (i < data->nb_philos)
    {
        if (get_time() - data->philos[i].last_meal_time > data->time_to_die)
        {

            print_status(&data->philos[i] ,"died");
            pthread_mutex_lock(&data->sim_mutex);
            data->sim_running = 0;
            pthread_mutex_unlock(&data->sim_mutex);
            return;
        }
        i++;
    }
}

void check_all_ate(t_data *data)
{
    int i;
    int count;
    count = 0;
    i = 0;
    if (data->must_eat == -1)
        return;
    while (i < data->nb_philos)
    {
        if (data->philos[i].meals_eaten >= data->must_eat)
            count++;
        i++;
    }
    if (count == data->nb_philos)
    {
        pthread_mutex_lock(&data->sim_mutex);
        data->sim_running = 0;
        pthread_mutex_unlock(&data->sim_mutex);     
    }
} 

void *monitor_routine(void *arg)
{
    t_data *data;
    data = (t_data *) arg;
    while (is_sim_running(data) != 0)
    {
        check_death(data);
        usleep(500);
        check_all_ate(data);
    }
    return(NULL); 
}
