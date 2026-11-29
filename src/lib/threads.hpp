#pragma once

#include <pthread.h>

struct RunState {
    pthread_mutex_t mutex;
    bool running;

    RunState() {
        pthread_mutex_init(&mutex, NULL);
        running = true;
    }

    ~RunState() {
        pthread_mutex_destroy(&mutex);
    }
};

bool is_running(RunState* state);

void* th_wr_sec(void* arg);
void* th_wr_hour(void* arg);
void* th_wr_day(void* arg);
