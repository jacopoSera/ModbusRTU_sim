// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Jacopo Serafin

#include "log.h"


/**< Used to log elapsed time since start of program */
struct timespec start_time = {0};


// TODO: Substitute printf with log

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