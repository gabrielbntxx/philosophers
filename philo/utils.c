#include "philo.h"

int ft_atoi(const char *str)
{
    int i = 0;
    int sign = 1;
    int result = 0;

    while (str[i] == ' ' || str[i] == '\t' || str[i] == '\n'
	|| str[i] == '\v' || str[i] == '\f' || str[i] == '\r')
	{
		i++;
	}
    while (str[i] == '+' || str[i] == '-')
    {
        if (str[i] == '-')
        {
            sign = -1;
        }
        i++;
    }
    while (str[i] && (str[i] >= '0' && str[i] <= '9'))
    {
        result = (result * 10) + str[i] - '0';
        i++;
    } 
    return(result * sign);
}

long long get_time(void)
{
    struct timeval tv;   
    long long result;
    gettimeofday(&tv, NULL);
    result = (tv.tv_sec * 1000) + (tv.tv_usec / 1000);
    return(result);
}

 void  ft_usleep(long long ms)
 {
    long long start;
    start = get_time();
    while ((get_time() - start) < ms)
    {
        usleep(100);
    }
 }

int is_sim_running(t_data *data)
{
    int running;
    pthread_mutex_lock(&data->sim_mutex);
    running = data->sim_running;
    pthread_mutex_unlock(&data->sim_mutex);
    return(running);
}

void print_status(t_philo *philo, char* message)
{
    long long timestamp_ms;
    timestamp_ms = get_time() - philo->data->start_time;
    pthread_mutex_lock(&philo->data->print_mutex);
    if (is_sim_running(philo->data) != 0)
        printf("%lld %d %s\n", timestamp_ms, philo->id, message);
    pthread_mutex_unlock(&philo->data->print_mutex);
}