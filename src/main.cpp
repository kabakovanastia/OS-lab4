#include <iostream>
#include <string>
#include <pthread.h>

#include "lib/threads.hpp"
#include "lib/definitions.hpp"


int main(int argc, char** argv) {

    RunState state;

    pthread_t th_sec;
    pthread_t th_hour;
    pthread_t th_day;

    int result;

    result = pthread_create(
        &th_sec,
        NULL,
        th_wr_sec,
        &state
    );

    if (result != 0) {
        std::cerr << "Error creating second thread"
                  << std::endl;
        return 1;
    }


    result = pthread_create(
        &th_hour,
        NULL,
        th_wr_hour,
        &state
    );

    if (result != 0) {

        pthread_mutex_lock(&state.mutex);
        state.running = false;
        pthread_mutex_unlock(&state.mutex);

        pthread_join(th_sec, NULL);

        std::cerr << "Error creating hour thread"
                  << std::endl;

        return 1;
    }


    result = pthread_create(
        &th_day,
        NULL,
        th_wr_day,
        &state
    );

    if (result != 0) {

        pthread_mutex_lock(&state.mutex);
        state.running = false;
        pthread_mutex_unlock(&state.mutex);

        pthread_join(th_sec, NULL);
        pthread_join(th_hour, NULL);

        std::cerr << "Error creating day thread"
                  << std::endl;

        return 1;
    }


    std::string str;

    while (true) {

        std::cout << "[q]uit: ";

        std::cin >> str;

        if (!std::cin || str == "q") {

            pthread_mutex_lock(&state.mutex);

            state.running = false;

            pthread_mutex_unlock(&state.mutex);

            break;
        }
    }


    pthread_join(th_sec, NULL);
    pthread_join(th_hour, NULL);
    pthread_join(th_day, NULL);


    std::cout << "Program finished." << std::endl;

    return 0;
}
