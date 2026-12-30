// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Jacopo Serafin
#ifndef __LOG_H
#define __LOG_H

#include <time.h>
/**
 * First super-simple version
 * with macro on stderr. No order
 * is enforced betwween threads
 * (ok for first version)
 * 
 * Limit:
 * 6 digits for seconds.
 * 
 * Future rework -> zlog
 */

typedef enum
{
    LOG_NONE = 0,
    LOG_INFO,
    LOG_WARN,
    LOG_ERR
} log_level_t;

// No logging by default
#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_NONE
#endif


struct timespec LogElapsedTime(void);
void LogInit(void);


// TODO: __FILE__, __LINE__ useful??

#define pvt_LOG_(_lvl, _lvl_str, _task, fmt, ...) \
        do\
        {\
            if((_lvl) >= LOG_LEVEL && (LOG_LEVEL != LOG_NONE))\
            {\
                struct timespec _pvt_time = LogElapsedTime();\
                fprintf(stderr, "[%6ld.%03ld][%-10s][%-5s]: " fmt "\n",\
                    _pvt_time.tv_sec, _pvt_time.tv_nsec / 1000000L,\
                    _task, _lvl_str, ##__VA_ARGS__);\
            }\
        } while (0)
        

#define LOG_INFO(_task, ...)    pvt_LOG_(LOG_INFO, "INFO", _task, __VA_ARGS__)
#define LOG_WARN(_task, ...)    pvt_LOG_(LOG_WARN, "WARN", _task, __VA_ARGS__)
#define LOG_ERR(_task, ...)     pvt_LOG_(LOG_ERR, "ERR", _task, __VA_ARGS__)





#endif /* __LOG_H */