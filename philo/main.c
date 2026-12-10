#include "philo.h"

int main(int argc, char **argv)
{
    t_data data;

    if (!parse_args(argc, argv, &data))
        return(1);
    init_data(&data);
    start_simulation(&data);
    join_threads(&data);
    cleanup(&data);
    return(0);
}
   