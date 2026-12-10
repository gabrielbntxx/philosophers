#include "philo.h"

int parse_args(int argc, char **argv, t_data *data)
{
    if (argc < 5 || argc > 6)
    {
         write(2, "error\n", 6);
        return(0);
    }
    if (!check_values(argc, argv))
    {
        write(2, "error\n", 6);
        return(0); 
    }
    if (!check_positive_values(argc, argv))
    {
        write(2, "error\n", 6);
        return(0); 
    }
    if (argc == 5)
        data->must_eat = -1;
    else
        data->must_eat = ft_atoi(argv[5]);
    data->nb_philos = ft_atoi(argv[1]);
    data->time_to_die = ft_atoi(argv[2]);
    data->time_to_eat = ft_atoi(argv[3]);
    data->time_to_sleep = ft_atoi(argv[4]);
    return(1);
}

int is_valid_number(char *str)
{
    int i;
    i = 0;
    while (str[i])
    {
        if (str[i] < '0' || str[i] > '9')
        {
            return(0);
             
        }
        i++;
    }
    return(1);
}

int check_values(int argc, char **argv)
{
    if (!is_valid_number(argv[1]))
        return(0);
    if (!is_valid_number(argv[2]))
        return(0);
    if (!is_valid_number(argv[3]))
        return(0);
    if (!is_valid_number(argv[4]))
        return(0);
    if (argc == 6)
    {
        if (!is_valid_number(argv[5]))
            return(0);
    }
    return(1);
}

int check_positive_values(int argc, char **argv)
{
    if (ft_atoi(argv[1]) <= 0)
        return(0);
    if (ft_atoi(argv[2]) <= 0)
        return(0);
    if (ft_atoi(argv[3]) <= 0)
        return(0);
    if (ft_atoi(argv[4]) <= 0)
        return(0);
    if (argc == 6)
    {
        if (ft_atoi(argv[5]) <= 0)
            return(0);
    } 
    return(1);  
}
