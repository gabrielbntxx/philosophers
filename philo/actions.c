#include "philo.h"

  int     take_forks(t_philo *philo) 
  {
    pthread_mutex_lock(philo->left_fork);
    if (!is_sim_running(philo->data))
    {
        pthread_mutex_unlock(philo->left_fork);
        return(0);
    }
    print_status(philo, "has taken a fork");
    pthread_mutex_lock(philo->right_fork);
    if (!is_sim_running(philo->data))
    {
        pthread_mutex_unlock(philo->right_fork);
        pthread_mutex_unlock(philo->left_fork); 
        return(0);
    }
    print_status(philo, "has taken a fork");
    return(1);
  } 

  void    philo_eat(t_philo *philo)        
  {
    philo->last_meal_time = get_time();
    philo->meals_eaten++;
    print_status(philo, "is eating");
    ft_usleep(philo->data->time_to_eat);
  }  

  void    release_forks(t_philo *philo)          
  {
    pthread_mutex_unlock(philo->left_fork);
    pthread_mutex_unlock(philo->right_fork);
  } 
 
  void    philo_sleep(t_philo *philo)   
  {
    print_status(philo, "is sleeping");
    ft_usleep(philo->data->time_to_sleep);
  }             

  void    philo_think(t_philo *philo)  
  {
    print_status(philo, "is thinking");
  }                                     