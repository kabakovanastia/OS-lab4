
#include "threads.hpp"
#include "definitions.hpp"
#include "utils.hpp"
#include "my_serial.hpp"

#include <pthread.h>
#include <unistd.h>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>
#include <iostream>


#ifdef __APPLE__
    std::string PORT = "/dev/ttys001";
#elif defined(__linux__)
    std::string PORT = "/dev/pts/4";
#else
    std::string PORT = "COM4";
#endif


pthread_mutex_t SEC_MUT = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t HOUR_MUT = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t DAY_MUT = PTHREAD_MUTEX_INITIALIZER;


bool is_running(RunState* state) {

    pthread_mutex_lock(&state->mutex);

    bool result = state->running;

    pthread_mutex_unlock(&state->mutex);

    return result;
}


static void wait_period(RunState* state, size_t seconds) {

    size_t i;

    for (i = 0; i < seconds; i++) {

        if (!is_running(state))
            break;

        sleep(1);
    }
}



void* th_wr_sec(void* arg) {

    RunState* state = (RunState*)arg;

    const char* env_port = getenv("SERIAL_PORT");

    std::string port = PORT;

    if (env_port != NULL)
        port = env_port;

    cplib::SerialPort sp(
        port,
        cplib::SerialPort::BAUDRATE_115200
    );

    
    std::ofstream file(LOG_SEC.c_str(), std::ios::app);
    

    sp.SetTimeout(1.0);

    char buffer[MY_PORT_READ_BUF + 1];

    while (*is_running) {
        char buffer[MY_PORT_READ_BUF + 1];
        size_t bytes_read = 0;

        int result = sp.Read(buffer, MY_PORT_READ_BUF, &bytes_read);

        if (result != cplib::SerialPort::RE_OK || bytes_read == 0)
            continue;

        buffer[bytes_read] = '\0';

        std::istringstream stream(buffer);
        double temp;

        if (!(stream >> temp))
            continue;

        time_t loc_time = get_local_time();

        pthread_mutex_lock(&SEC_MUT);
        remove_out_of_period_and_add(LOG_SEC, loc_time, temp, Period::Day);
        pthread_mutex_unlock(&SEC_MUT);
    }

    sp.Close();

    return NULL;
}



void* th_wr_hour(void* arg) {

    RunState* state = (RunState*)arg;

    while (is_running(state)) {

        // wait_period(state, get_period_val(Hour));
        wait_period(state, 5);

        if (!is_running(state))
            break;

        {
            std::ofstream file(
                LOG_HOUR.c_str(),
                std::ios::app
            );
        }

        time_t loc_time = get_local_time();

        pthread_mutex_lock(&SEC_MUT);

        std::ifstream sec_log(LOG_SEC.c_str());

        double temper = get_avg_temp(
            sec_log,
            loc_time,
            Hour
        );

        sec_log.close();

        pthread_mutex_unlock(&SEC_MUT);


        pthread_mutex_lock(&HOUR_MUT);

        remove_out_of_period_and_add(
            LOG_HOUR,
            loc_time,
            temper,
            Month
        );

        pthread_mutex_unlock(&HOUR_MUT);
    }

    return NULL;
}


void* th_wr_day(void* arg) {

    RunState* state = (RunState*)arg;

    while (is_running(state)) {

        // wait_period(state, get_period_val(Day));
        wait_period(state, 10);

        if (!is_running(state))
            break;

        {
            std::ofstream file(
                LOG_DAY.c_str(),
                std::ios::app
            );
        }

        time_t loc_time = get_local_time();

        pthread_mutex_lock(&HOUR_MUT);

        std::ifstream hour_log(LOG_HOUR.c_str());

        double temper = get_avg_temp(
            hour_log,
            loc_time,
            Day
        );

        hour_log.close();

        pthread_mutex_unlock(&HOUR_MUT);


        pthread_mutex_lock(&DAY_MUT);

        remove_out_of_period_and_add(
            LOG_DAY,
            loc_time,
            temper,
            Year
        );

        pthread_mutex_unlock(&DAY_MUT);
    }

    return NULL;
}
