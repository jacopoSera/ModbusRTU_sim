// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Jacopo Serafin

#include "log.h"
#include "com.h"
#include <stdio.h>

/**< Used to log elapsed time since start of program */
struct timespec start_time = {0};



/**
 * _Thread_local makes a copy for each thread.
 */
static _Thread_local char thread_name[THREAD_NAME_DIM] = "?";




void LogInit(void)
{
    clock_gettime(CLOCK_MONOTONIC, &start_time);
}


struct timespec LogElapsedTime(void)
{
    struct timespec now;

    clock_gettime(CLOCK_MONOTONIC, &now);

    now.tv_sec -= start_time.tv_sec;
    now.tv_nsec -= start_time.tv_nsec;

    // if less than a sec is elapsed
    if(now.tv_nsec < 0)
    {
        now.tv_sec--;
        now.tv_nsec += 1000000000L;
    }

    return now;
}

const char* log_thread_name(void)
{
    return thread_name;
}


void log_thread_set_name(const char* name)
{
    snprintf(thread_name, sizeof(thread_name), "%s", name);
}