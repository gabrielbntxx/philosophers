#include "philo.h"

int           init_data(t_data *data)
{
    data->start_time = get_time();
    if (pthread_mutex_init(&data->sim_mutex, NULL) != 0)                        
    {
        write(2, "error\n", 6);
        return(0);
    }
    if (pthread_mutex_init(&data->print_mutex, NULL) != 0)
    {
        write(2, "error\n", 6);
        return(0);
    }
    data->forks = NULL;
    data->philos = NULL;
    data->sim_running = 1;
    if (!init_forks(data))                                                      
      return (0);    
    if (!init_philos(data))                                                     
      return (0);                                                             
    return(1);
} 

int           init_forks(t_data *data)     
{
    int i;
    i = 0;
    data->forks = malloc(data->nb_philos * sizeof(pthread_mutex_t));
    if (!data->forks)
        return(0);
    while(i < data->nb_philos)
    {
        if (pthread_mutex_init(&data->forks[i], NULL) != 0)                         
            return (0);    
        i++;
    }
    return(1);
}

int           init_philos(t_data *data)         
{
    int i;
    i = 0;
    data->philos = malloc(data->nb_philos * sizeof(t_philo));
    if (!data->philos)
        return(0);
    
    while (i < data->nb_philos)
    {
        data->philos[i].id = i + 1;                                                 
        data->philos[i].meals_eaten = 0;                                            
        data->philos[i].last_meal_time = data->start_time;                          
        data->philos[i].data = data;   
        if (i % 2 == 0)                                                             
        {                                                                           
            data->philos[i].left_fork = &data->forks[i];                            
            data->philos[i].right_fork = &data->forks[(i + 1) % data->nb_philos];   
        }                                                                           
        else                                                                        
        {                                                                           
            data->philos[i].left_fork = &data->forks[(i + 1) % data->nb_philos];    
            data->philos[i].right_fork = &data->forks[i];                           
        }  
        i++;  
    }  
    return(1);
}   
                     

int           start_simulation(t_data *data)  
{
    int i;
    i = 0;
    while (i < data->nb_philos)
    {
        if(pthread_create(&data->philos[i].thread, NULL, philo_routine, &data->philos[i]) != 0)
            return(0);
        i++;
    }
    if (pthread_create(&data->monitor_thread, NULL, monitor_routine, data) != 0)
        return(0);
    return(1);
}