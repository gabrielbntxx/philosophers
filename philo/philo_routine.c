#include "philo.h"

void *philo_routine(void *arg)
{
    t_philo *philo;
    philo = (t_philo *) arg;
    if (philo->data->nb_philos == 1)
    {
        pthread_mutex_lock(philo->left_fork);
        print_status(philo, "has taken a fork");
        ft_usleep(philo->data->time_to_die);
        pthread_mutex_unlock(philo->left_fork);
        return(NULL); 
    }
    if (philo->data->nb_philos > 1)
    {
        if (philo->id % 2 == 0)
            ft_usleep(1);
        while (is_sim_running(philo->data))                                        
        {                                                                          
            take_forks(philo);                                                     
            philo_eat(philo);                                                      
            release_forks(philo);                                                  
            philo_sleep(philo);                                                    
            philo_think(philo);                                                    
        }                                                                          
    }
    return(NULL);
}
